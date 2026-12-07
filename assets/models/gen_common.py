import math
import os
import random
import struct
import zlib

UP = (0.0, 1.0, 0.0)


def add(a, b):
    return (a[0] + b[0], a[1] + b[1], a[2] + b[2])


def sub(a, b):
    return (a[0] - b[0], a[1] - b[1], a[2] - b[2])


def scale(a, s):
    return (a[0] * s, a[1] * s, a[2] * s)


def dot(a, b):
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]


def cross(a, b):
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


def neg(a):
    return (-a[0], -a[1], -a[2])


def normalize(a):
    length = math.sqrt(dot(a, a)) or 1.0
    return scale(a, 1.0 / length)


def wall_right(normal):
    return cross(neg(normal), UP)


class ObjWriter:
    def __init__(self, folder, name, materials):
        self.folder = folder
        self.name = name
        self.materials = materials
        self.lines = []
        self.vertex_count = 0
        self.faces = {}

    def polygon(self, material, vertices):
        start = self.vertex_count + 1
        for position, uv, normal in vertices:
            self.lines.append(f"v {position[0]:.4f} {position[1]:.4f} {position[2]:.4f}")
            self.lines.append(f"vt {uv[0]:.4f} {uv[1]:.4f}")
            self.lines.append(f"vn {normal[0]:.4f} {normal[1]:.4f} {normal[2]:.4f}")
        self.vertex_count += len(vertices)
        indices = range(start, start + len(vertices))
        self.faces.setdefault(material, []).append("f " + " ".join(f"{i}/{i}/{i}" for i in indices))

    def rect(self, material, center, right, up, width, height, uv=None):
        normal = cross(right, up)
        corners = [
            add(add(center, scale(right, -width / 2)), scale(up, -height / 2)),
            add(add(center, scale(right, width / 2)), scale(up, -height / 2)),
            add(add(center, scale(right, width / 2)), scale(up, height / 2)),
            add(add(center, scale(right, -width / 2)), scale(up, height / 2)),
        ]
        if uv is None:
            uvs = [(0, 0), (1, 0), (1, 1), (0, 1)]
        else:
            uvs = [(dot(p, right) / uv[0], dot(p, up) / uv[1]) for p in corners]
        self.polygon(material, [(p, t, normal) for p, t in zip(corners, uvs)])

    def wall(self, material, normal, start, end, bottom, top, uv=None):
        center = ((start[0] + end[0]) / 2, (bottom + top) / 2, (start[1] + end[1]) / 2)
        self.rect(material, center, wall_right(normal), UP, math.dist(start, end), top - bottom, uv)

    def floor(self, material, x_range, z_range, y, uv=None):
        center = ((x_range[0] + x_range[1]) / 2, y, (z_range[0] + z_range[1]) / 2)
        self.rect(material, center, (1, 0, 0), (0, 0, -1), x_range[1] - x_range[0], z_range[1] - z_range[0], uv)

    def ceiling(self, material, x_range, z_range, y, uv=None):
        center = ((x_range[0] + x_range[1]) / 2, y, (z_range[0] + z_range[1]) / 2)
        self.rect(material, center, (1, 0, 0), (0, 0, 1), x_range[1] - x_range[0], z_range[1] - z_range[0], uv)

    def oriented_box(self, material, center, right, up, size, front_material=None, uv=None):
        forward = cross(right, up)
        sx, sy, sz = size
        front = front_material or material
        self.rect(front, add(center, scale(forward, sz / 2)), right, up, sx, sy, uv)
        self.rect(material, add(center, scale(forward, -sz / 2)), neg(right), up, sx, sy, uv)
        self.rect(material, add(center, scale(right, sx / 2)), neg(forward), up, sz, sy, uv)
        self.rect(material, add(center, scale(right, -sx / 2)), forward, up, sz, sy, uv)
        self.rect(material, add(center, scale(up, sy / 2)), right, neg(forward), sx, sz, uv)
        self.rect(material, add(center, scale(up, -sy / 2)), right, forward, sx, sz, uv)

    def box(self, material, minimum, maximum, front_material=None, facing=(0, 0, 1), uv=None):
        center = tuple((a + b) / 2 for a, b in zip(minimum, maximum))
        size_world = tuple(b - a for a, b in zip(minimum, maximum))
        right = wall_right(facing)
        size = (abs(dot(size_world, right)), size_world[1], abs(dot(size_world, facing)))
        self.oriented_box(material, center, right, UP, size, front_material, uv)

    def cylinder(self, material, start, end, radius, segments=16, caps=True, cap_material=None):
        axis = normalize(sub(end, start))
        helper = (1, 0, 0) if abs(axis[0]) < 0.9 else (0, 0, 1)
        side_a = normalize(cross(axis, helper))
        side_b = cross(axis, side_a)
        ring = []
        for i in range(segments + 1):
            angle = 2 * math.pi * i / segments
            ring.append(add(scale(side_a, math.cos(angle)), scale(side_b, math.sin(angle))))
        for i in range(segments):
            a, b = ring[i], ring[i + 1]
            u0, u1 = i / segments, (i + 1) / segments
            self.polygon(material, [
                (add(start, scale(a, radius)), (u0, 0), a),
                (add(start, scale(b, radius)), (u1, 0), b),
                (add(end, scale(b, radius)), (u1, 1), b),
                (add(end, scale(a, radius)), (u0, 1), a),
            ])
        if caps:
            cap = cap_material or material
            for center, normal, order in ((end, axis, 1), (start, neg(axis), -1)):
                points = ring[:-1][::order]
                self.polygon(cap, [(add(center, scale(p, radius)), (0.5 + p_u * 0.5, 0.5 + p_v * 0.5), normal)
                                   for p in points for p_u, p_v in [(dot(p, side_a), dot(p, side_b))]])

    def lathe(self, material, base, profile, segments=24, cap_bottom=True, cap_top=False):
        heights = [h for _, h in profile]
        span = (max(heights) - min(heights)) or 1.0
        for j in range(len(profile) - 1):
            (r0, h0), (r1, h1) = profile[j], profile[j + 1]
            slope = (r0 - r1)
            for i in range(segments):
                a0 = 2 * math.pi * i / segments
                a1 = 2 * math.pi * (i + 1) / segments
                verts = []
                for (r, h, a, u) in ((r0, h0, a0, i), (r0, h0, a1, i + 1), (r1, h1, a1, i + 1), (r1, h1, a0, i)):
                    direction = (math.cos(a), 0, math.sin(a))
                    normal = normalize((direction[0] * (h1 - h0 or 1e-4), slope, direction[2] * (h1 - h0 or 1e-4)))
                    position = (base[0] + direction[0] * r, base[1] + h, base[2] + direction[2] * r)
                    verts.append((position, (u / segments, (h - min(heights)) / span), normal))
                verts = [verts[0], verts[3], verts[2], verts[1]]
                self.polygon(material, verts)
        if cap_bottom and profile[0][0] > 0:
            r, h = profile[0]
            self.polygon(material, [((base[0] + math.cos(a) * r, base[1] + h, base[2] + math.sin(a) * r),
                                     (0.5 + math.cos(a) * 0.5, 0.5 + math.sin(a) * 0.5), (0, -1, 0))
                                    for a in [2 * math.pi * i / segments for i in range(segments)]])
        if cap_top and profile[-1][0] > 0:
            r, h = profile[-1]
            self.polygon(material, [((base[0] + math.cos(a) * r, base[1] + h, base[2] + math.sin(a) * r),
                                     (0.5 + math.cos(a) * 0.5, 0.5 + math.sin(a) * 0.5), (0, 1, 0))
                                    for a in [2 * math.pi * i / segments for i in range(segments)][::-1]])

    def torus(self, material, center, ring_radius, tube_radius, segments=20):
        for i in range(segments):
            a0 = 2 * math.pi * i / segments
            a1 = 2 * math.pi * (i + 1) / segments
            start = (center[0] + math.cos(a0) * ring_radius, center[1], center[2] + math.sin(a0) * ring_radius)
            end = (center[0] + math.cos(a1) * ring_radius, center[1], center[2] + math.sin(a1) * ring_radius)
            self.cylinder(material, start, end, tube_radius, segments=8, caps=False)

    def lever_handle(self, material, face_point, right, normal, toward_center=-1):
        rose_center = add(face_point, scale(normal, 0.006))
        self.oriented_box(material, rose_center, right, UP, (0.05, 0.16, 0.012))
        knob_end = add(face_point, scale(normal, 0.065))
        self.cylinder(material, add(face_point, scale(normal, 0.01)), knob_end, 0.011, segments=10)
        lever_center = add(add(knob_end, scale(right, toward_center * 0.055)), scale(normal, -0.004))
        self.oriented_box(material, lever_center, right, UP, (0.13, 0.022, 0.018))
        lock_center = add(add(face_point, scale(UP, -0.05)), scale(normal, 0.014))
        self.cylinder(material, add(face_point, scale(UP, -0.05)), lock_center, 0.009, segments=10)

    def save(self):
        with open(os.path.join(self.folder, self.name + ".mtl"), "w") as mtl:
            for material in self.faces:
                mtl.write(f"newmtl {material}\nmap_Kd {self.materials[material]}\n\n")
        with open(os.path.join(self.folder, self.name + ".obj"), "w") as obj:
            obj.write(f"mtllib {self.name}.mtl\n")
            obj.write("\n".join(self.lines) + "\n")
            for material, faces in self.faces.items():
                obj.write(f"usemtl {material}\n")
                obj.write("\n".join(faces) + "\n")


def write_png(folder, name, width, height, pixel, alpha=False):
    channels = 4 if alpha else 3
    rows = bytearray()
    for y in range(height):
        rows.append(0)
        for x in range(width):
            color = pixel(x, height - 1 - y)
            if alpha and len(color) == 3:
                color = (*color, 255)
            rows.extend(max(0, min(255, int(c))) for c in color[:channels])

    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data) & 0xFFFFFFFF)

    header = struct.pack(">IIBBBBB", width, height, 8, 6 if alpha else 2, 0, 0, 0)
    png = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", header) + chunk(b"IDAT", zlib.compress(bytes(rows), 6)) + chunk(b"IEND", b"")
    with open(os.path.join(folder, name), "wb") as file:
        file.write(png)


class Noise:
    def __init__(self, seed, grid=64):
        rng = random.Random(seed)
        self.grid = grid
        self.values = [[rng.uniform(-1, 1) for _ in range(grid)] for _ in range(grid)]
        self.white = [[rng.random() for _ in range(512)] for _ in range(512)]

    def value(self, x, y):
        g = self.grid
        x0, y0 = int(math.floor(x)), int(math.floor(y))
        fx, fy = x - x0, y - y0
        fx, fy = fx * fx * (3 - 2 * fx), fy * fy * (3 - 2 * fy)
        v = self.values
        a = v[y0 % g][x0 % g]
        b = v[y0 % g][(x0 + 1) % g]
        c = v[(y0 + 1) % g][x0 % g]
        d = v[(y0 + 1) % g][(x0 + 1) % g]
        return (a * (1 - fx) + b * fx) * (1 - fy) + (c * (1 - fx) + d * fx) * fy

    def fbm(self, x, y, octaves=4):
        total, amplitude, frequency = 0.0, 0.5, 1.0
        for _ in range(octaves):
            total += self.value(x * frequency, y * frequency) * amplitude
            amplitude *= 0.5
            frequency *= 2.0
        return total

    def speck(self, x, y):
        return self.white[y % 512][x % 512]


def shade(color, amount):
    return tuple(c + amount for c in color)


def mix(a, b, t):
    return tuple(x + (y - x) * t for x, y in zip(a, b))


def draw_text(pixel_font_rows, text, x, y, px, py, size=1):
    column = (px - x) // size
    row = (py - y) // size
    if row < 0 or row >= 5 or column < 0:
        return False
    index, offset = divmod(column, 4)
    if index >= len(text) or offset == 3:
        return False
    glyph = pixel_font_rows.get(text[index])
    return bool(glyph and glyph[4 - row][offset] == "#")


FONT = {
    "0": ["###", "#.#", "#.#", "#.#", "###"], "1": [".#.", "##.", ".#.", ".#.", "###"],
    "2": ["###", "..#", "###", "#..", "###"], "3": ["###", "..#", "###", "..#", "###"],
    "4": ["#.#", "#.#", "###", "..#", "..#"], "5": ["###", "#..", "###", "..#", "###"],
    "6": ["###", "#..", "###", "#.#", "###"], "7": ["###", "..#", "..#", "..#", "..#"],
    "8": ["###", "#.#", "###", "#.#", "###"], "9": ["###", "#.#", "###", "..#", "###"],
    ":": ["...", ".#.", "...", ".#.", "..."], "E": ["###", "#..", "##.", "#..", "###"],
    "X": ["#.#", "#.#", ".#.", "#.#", "#.#"], "I": ["###", ".#.", ".#.", ".#.", "###"],
    "T": ["###", ".#.", ".#.", ".#.", ".#."], "F": ["###", "#..", "##.", "#..", "#.."],
    "R": ["##.", "#.#", "##.", "#.#", "#.#"], "B": ["##.", "#.#", "##.", "#.#", "##."],
    "L": ["#..", "#..", "#..", "#..", "###"], "A": [".#.", "#.#", "###", "#.#", "#.#"],
    "P": ["##.", "#.#", "##.", "#..", "#.."], "H": ["#.#", "#.#", "###", "#.#", "#.#"],
    "M": ["#.#", "###", "###", "#.#", "#.#"], "C": ["###", "#..", "#..", "#..", "###"],
    "Y": ["#.#", "#.#", ".#.", ".#.", ".#."], " ": ["...", "...", "...", "...", "..."],
}
