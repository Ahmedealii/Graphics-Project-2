import json
import math
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
DOWNLOADS = os.path.join(HERE, "downloads")

SKELETON_SOURCE = os.path.join("free_low-poly_pbr__bsdf_textured_human_skeleton", "scene.gltf")
SKELETON_TEXTURE = os.path.join("free_low-poly_pbr__bsdf_textured_human_skeleton", "textures", "CC0_TexturesDirty-Bone-2k_baseColor.jpeg")
SKELETON_NODES = range(3, 20)
SKELETON_HEIGHT = 1.70
SHOULDER = (0.175, 1.38)
SHOULDER_BLEND = (0.155, 0.195)
ARM_DROP_DEGREES = 80.0

TORSO_SOURCE = "lungs (1).glb"
TORSO_HEIGHT = 0.5

COMPONENT_FORMATS = {5126: "f", 5125: "I", 5123: "H", 5121: "B"}
TYPE_SIZES = {"SCALAR": 1, "VEC2": 2, "VEC3": 3, "VEC4": 4}
IDENTITY = [1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1]


def mat_mul(a, b):
    return [sum(a[k * 4 + r] * b[c * 4 + k] for k in range(4)) for c in range(4) for r in range(4)]


def node_matrix(node):
    if "matrix" in node:
        return node["matrix"]
    tx, ty, tz = node.get("translation", [0, 0, 0])
    qx, qy, qz, qw = node.get("rotation", [0, 0, 0, 1])
    sx, sy, sz = node.get("scale", [1, 1, 1])
    rotation = [
        1 - 2 * (qy * qy + qz * qz), 2 * (qx * qy + qz * qw), 2 * (qx * qz - qy * qw), 0,
        2 * (qx * qy - qz * qw), 1 - 2 * (qx * qx + qz * qz), 2 * (qy * qz + qx * qw), 0,
        2 * (qx * qz + qy * qw), 2 * (qy * qz - qx * qw), 1 - 2 * (qx * qx + qy * qy), 0,
        0, 0, 0, 1,
    ]
    scale = [sx, 0, 0, 0, 0, sy, 0, 0, 0, 0, sz, 0, 0, 0, 0, 1]
    translation = [1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, tx, ty, tz, 1]
    return mat_mul(translation, mat_mul(rotation, scale))


def transform_point(m, p):
    return [m[r] * p[0] + m[4 + r] * p[1] + m[8 + r] * p[2] + m[12 + r] for r in range(3)]


def transform_normal(m, n):
    v = [m[r] * n[0] + m[4 + r] * n[1] + m[8 + r] * n[2] for r in range(3)]
    length = math.sqrt(sum(c * c for c in v)) or 1.0
    return [c / length for c in v]


def load(path):
    with open(path, "rb") as f:
        data = f.read()
    if data[:4] == b"glTF":
        json_length = struct.unpack_from("<I", data, 12)[0]
        gltf = json.loads(data[20:20 + json_length])
        binary_start = 20 + json_length + 8
        binary_length = struct.unpack_from("<I", data, 20 + json_length)[0]
        return gltf, data[binary_start:binary_start + binary_length]
    gltf = json.loads(data)
    with open(os.path.join(os.path.dirname(path), gltf["buffers"][0]["uri"]), "rb") as f:
        return gltf, f.read()


def embedded_image(gltf, binary, index):
    view = gltf["bufferViews"][gltf["images"][index]["bufferView"]]
    start = view.get("byteOffset", 0)
    return binary[start:start + view["byteLength"]]


def read_accessor(gltf, binary, index):
    accessor = gltf["accessors"][index]
    view = gltf["bufferViews"][accessor["bufferView"]]
    fmt = COMPONENT_FORMATS[accessor["componentType"]]
    width = TYPE_SIZES[accessor["type"]]
    item_size = struct.calcsize("<" + fmt) * width
    stride = view.get("byteStride", item_size)
    start = view.get("byteOffset", 0) + accessor.get("byteOffset", 0)
    items = []
    for i in range(accessor["count"]):
        values = struct.unpack_from("<" + fmt * width, binary, start + i * stride)
        items.append(values if width > 1 else values[0])
    return items


def world_matrices(gltf):
    matrices = {}

    def visit(index, parent):
        matrix = mat_mul(parent, node_matrix(gltf["nodes"][index]))
        matrices[index] = matrix
        for child in gltf["nodes"][index].get("children", []):
            visit(child, matrix)

    for root in gltf["scenes"][gltf.get("scene", 0)]["nodes"]:
        visit(root, IDENTITY)
    return matrices


def collect_triangles(gltf, binary, node_indices):
    matrices = world_matrices(gltf)
    mesh = {"positions": [], "normals": [], "uvs": [], "indices": [], "parts": []}
    for node_index in node_indices:
        node = gltf["nodes"][node_index]
        if "mesh" not in node:
            continue
        part = gltf["nodes"][node_index - 1].get("name", "") if node_index > 0 else ""
        matrix = matrices[node_index]
        for primitive in gltf["meshes"][node["mesh"]]["primitives"]:
            attributes = primitive["attributes"]
            base = len(mesh["positions"])
            mesh["positions"] += [transform_point(matrix, p) for p in read_accessor(gltf, binary, attributes["POSITION"])]
            mesh["normals"] += [transform_normal(matrix, n) for n in read_accessor(gltf, binary, attributes["NORMAL"])]
            mesh["uvs"] += [list(uv) for uv in read_accessor(gltf, binary, attributes["TEXCOORD_0"])]
            count = len(mesh["positions"]) - base
            local = read_accessor(gltf, binary, primitive["indices"]) if "indices" in primitive else range(count)
            mesh["indices"] += [base + i for i in local]
            mesh["parts"] += [part] * count
    return mesh


def stand_on_floor(positions, height):
    low = [min(p[a] for p in positions) for a in range(3)]
    high = [max(p[a] for p in positions) for a in range(3)]
    scale = height / (high[1] - low[1])
    center_x = (low[0] + high[0]) / 2
    center_z = (low[2] + high[2]) / 2
    return [[(p[0] - center_x) * scale, (p[1] - low[1]) * scale, (p[2] - center_z) * scale] for p in positions]


def rotate_in_plane(u, v, degrees):
    angle = math.radians(degrees)
    return u * math.cos(angle) + v * math.sin(angle), -u * math.sin(angle) + v * math.cos(angle)


def lower_arms(mesh):
    for i, part in enumerate(mesh["parts"]):
        if not part.startswith("BONES_ARM"):
            continue
        x, y, z = mesh["positions"][i]
        side = 1.0 if x > 0 else -1.0
        blend = (abs(x) - SHOULDER_BLEND[0]) / (SHOULDER_BLEND[1] - SHOULDER_BLEND[0])
        degrees = ARM_DROP_DEGREES * min(max(blend, 0.0), 1.0)
        u, v = rotate_in_plane(abs(x) - SHOULDER[0], y - SHOULDER[1], degrees)
        mesh["positions"][i] = [side * (u + SHOULDER[0]), v + SHOULDER[1], z]
        nu, nv = rotate_in_plane(side * mesh["normals"][i][0], mesh["normals"][i][1], degrees)
        mesh["normals"][i] = [side * nu, nv, mesh["normals"][i][2]]


def pad4(data, filler=b"\x00"):
    return data + filler * ((4 - len(data) % 4) % 4)


def write_glb(name, mesh, image_bytes):
    positions = mesh["positions"]
    chunks = [
        b"".join(struct.pack("<3f", *p) for p in positions),
        b"".join(struct.pack("<3f", *n) for n in mesh["normals"]),
        b"".join(struct.pack("<2f", *uv) for uv in mesh["uvs"]),
        struct.pack("<%dI" % len(mesh["indices"]), *mesh["indices"]),
        image_bytes,
    ]
    views, offset, binary = [], 0, b""
    for chunk in chunks:
        views.append({"buffer": 0, "byteOffset": offset, "byteLength": len(chunk)})
        padded = pad4(chunk)
        binary += padded
        offset += len(padded)
    low = [min(p[a] for p in positions) for a in range(3)]
    high = [max(p[a] for p in positions) for a in range(3)]
    gltf = {
        "asset": {"version": "2.0"},
        "scene": 0,
        "scenes": [{"nodes": [0]}],
        "nodes": [{"mesh": 0, "name": name}],
        "meshes": [{"primitives": [{"attributes": {"POSITION": 0, "NORMAL": 1, "TEXCOORD_0": 2}, "indices": 3, "material": 0}]}],
        "materials": [{"name": name, "pbrMetallicRoughness": {"baseColorTexture": {"index": 0}, "metallicFactor": 0.0}}],
        "textures": [{"source": 0}],
        "images": [{"bufferView": 4, "mimeType": "image/jpeg"}],
        "accessors": [
            {"bufferView": 0, "componentType": 5126, "count": len(positions), "type": "VEC3", "min": low, "max": high},
            {"bufferView": 1, "componentType": 5126, "count": len(positions), "type": "VEC3"},
            {"bufferView": 2, "componentType": 5126, "count": len(positions), "type": "VEC2"},
            {"bufferView": 3, "componentType": 5125, "count": len(mesh["indices"]), "type": "SCALAR"},
        ],
        "bufferViews": views,
        "buffers": [{"byteLength": len(binary)}],
    }
    json_chunk = pad4(json.dumps(gltf, separators=(",", ":")).encode(), b" ")
    output = os.path.join(HERE, name + ".glb")
    with open(output, "wb") as out:
        out.write(struct.pack("<4sII", b"glTF", 2, 12 + 8 + len(json_chunk) + 8 + len(binary)))
        out.write(struct.pack("<I4s", len(json_chunk), b"JSON") + json_chunk)
        out.write(struct.pack("<I4s", len(binary), b"BIN\x00") + binary)
    print("wrote", output, len(positions), "vertices", len(mesh["indices"]) // 3, "triangles")


def convert_skeleton(downloads):
    gltf, binary = load(os.path.join(downloads, SKELETON_SOURCE))
    mesh = collect_triangles(gltf, binary, SKELETON_NODES)
    mesh["positions"] = stand_on_floor(mesh["positions"], SKELETON_HEIGHT)
    lower_arms(mesh)
    with open(os.path.join(downloads, SKELETON_TEXTURE), "rb") as f:
        write_glb("skeleton", mesh, f.read())


def convert_torso(downloads):
    gltf, binary = load(os.path.join(downloads, TORSO_SOURCE))
    mesh = collect_triangles(gltf, binary, range(len(gltf["nodes"])))
    mesh["positions"] = stand_on_floor(mesh["positions"], TORSO_HEIGHT)
    write_glb("anatomy_torso", mesh, embedded_image(gltf, binary, 0))


if __name__ == "__main__":
    downloads = sys.argv[1] if len(sys.argv) > 1 else DOWNLOADS
    convert_skeleton(downloads)
    convert_torso(downloads)
