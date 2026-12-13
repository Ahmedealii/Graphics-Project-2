import math
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from gen_common import FONT, UP, Noise, ObjWriter, add, draw_text, mix, scale, shade, wall_right, write_png

OUT = os.path.dirname(os.path.abspath(__file__))

ROOM_X = (-3.5, 3.5)
ROOM_Z = (-7.0, 7.0)
CEILING_HEIGHT = 3.0
DOOR_HEIGHT = 2.1
BENCH_HALF_LENGTH = 4.8
BENCH_DEPTH = 0.75
COUNTER_HEIGHT = 0.89
MODULE = 0.6
SPECIAL_STOOL = (2.45, 0.6)

SHARED = "../scene1/"
MATERIALS = {
    "floor": "floor_grey.png",
    "wall": "lab_wall_tall.png",
    "plaster": SHARED + "lab_ceiling.png",
    "skirting": SHARED + "lab_skirting.png",
    "door": SHARED + "door.png",
    "door_frame": SHARED + "door_frame.png",
    "steel": SHARED + "steel.png",
    "tube_diffuser": SHARED + "tube_diffuser.png",
    "fixture_white": SHARED + "fixture_white.png",
    "fire_red": SHARED + "fire_red.png",
    "blinds": SHARED + "blinds.png",
    "blind_bar": SHARED + "blind_bar.png",
    "bench_white": "bench_white.png",
    "bench_cabinet": "bench_cabinet.png",
    "handle_grey": "handle_grey.png",
    "countertop": "countertop.png",
    "splash_tiles": "splash_tiles.png",
    "socket": "socket.png",
    "knob_yellow": "knob_yellow.png",
    "knob_green": "knob_green.png",
    "bracket_blue": "bracket_blue.png",
    "glass": "glass.png",
    "screen": "screen.png",
    "led_clock": "led_clock.png",
    "black": "black.png",
    "ac_grille": "ac_grille.png",
    "diffuser": "diffuser.png",
    "window_glass": "window_glass.png",
    "grey_metal": "grey_metal.png",
    "grey_drawers": "grey_drawers.png",
    "dark_metal": "dark_metal.png",
    "wood_seat": "wood_seat.png",
    "black_metal": "black_metal.png",
    "emergency_box": "emergency_box.png",
    "organ_red": "organ_red.png",
    "organ_pink": "organ_pink.png",
    "shelf_cloth": "shelf_cloth.png",
    "paper": "paper.png",
    "calculator": "calculator.png",
    "plastic_white": "plastic_white.png",
    "liquid": "liquid.png",
    "liquid_white": "liquid_white.png",
    "cylinder_plastic": "cylinder_plastic.png",
    "goggles": "goggles.png",
    "strip_yellow": "strip_yellow.png",
    "strip_purple": "strip_purple.png",
    "cardboard": "cardboard.png",
    "hood_white": "hood_white.png",
    "hood_interior": "hood_interior.png",
    "hood_label": "hood_label.png",
    "periodic_table": "periodic_table.png",
}


def make_textures():
    noise = Noise(33)
    tile_tints = Noise(9, grid=4)

    def flat(color, amount=3, size=10):
        return lambda x, y: shade(color, noise.fbm(x / size, y / size) * amount)

    def floor_grey(x, y):
        local_x, local_y = x % 128, y % 128
        if local_x < 3 or local_y < 3:
            return (160, 161, 160)
        if local_x == 3 or local_y == 3:
            return (178, 179, 178)
        tint = tile_tints.values[y // 128][x // 128] * 5
        mottle = noise.fbm(x / 36, y / 36) * 8
        speck = -20 if noise.speck(x, y) > 0.987 else 0
        return shade((194, 195, 192), tint + mottle + speck)

    def lab_wall_tall(x, y):
        meters = y / 512 * CEILING_HEIGHT
        ao = 0.0
        if meters < 0.4:
            ao -= (0.4 - meters) / 0.4 * 14
        if meters > CEILING_HEIGHT - 0.2:
            ao -= (meters - (CEILING_HEIGHT - 0.2)) / 0.2 * 8
        return shade((238, 238, 235), noise.fbm(x / 50, y / 50) * 3 + ao)

    plinth_top = int(0.08 / 0.86 * 184)
    drawer_bottom = int(0.66 / 0.86 * 184)

    def bench_cabinet(x, y):
        if y < plinth_top:
            return (62, 64, 68)
        if x < 2 or x > 125 or y in (plinth_top, plinth_top + 1, drawer_bottom, drawer_bottom + 1) or y > 181:
            return (168, 170, 172)
        shadow = -6 if (y == drawer_bottom + 2 or x == 2) else 0
        return shade((232, 234, 234), noise.fbm(x / 30, y / 30) * 3 + shadow)

    def countertop(x, y):
        stain = max(0.0, noise.fbm(x / 70 + 9, y / 70 + 3)) * 22
        speck = 40 if noise.speck(x, y) > 0.994 else 0
        return shade((24, 24, 26), noise.fbm(x / 8, y / 8) * 4 + stain + speck)

    def splash_tiles(x, y):
        local_x, local_y = x % 128, y % 78
        if local_x < 2 or local_y < 2:
            return (172, 174, 176)
        edge = -5 if local_x < 5 or local_y < 5 else 0
        return shade((214, 216, 215), noise.fbm(x / 40, y / 40) * 3 + edge)

    def socket(x, y):
        edge = min(x, y, 31 - x, 31 - y)
        if edge < 2:
            return (198, 198, 194)
        distance = math.hypot(x - 15.5, y - 15.5)
        if distance < 3 and abs(x - 15.5) > 1:
            return (90, 90, 90)
        if (abs(x - 11) < 2 or abs(x - 20) < 2) and abs(y - 15.5) < 2:
            return (60, 60, 60)
        if distance < 11:
            return (222, 222, 218) if distance > 10 else (232, 232, 228)
        return (238, 238, 234)

    def screen(x, y):
        edge = min(x, y, 255 - x, 191 - y)
        if edge < 6:
            return (30, 30, 32)
        return shade((244, 244, 242), -abs(x - 128) / 128 * 6)

    def led_clock(x, y):
        if draw_text(FONT, "10:33:40", 10, 10, x, y, 3):
            return (240, 36, 26)
        return (16, 14, 14)

    def ac_grille(x, y):
        if y < 6 or y > 57 or x < 6 or x > 249:
            return (232, 232, 230)
        if (y - 6) % 7 < 3:
            return (150, 152, 152)
        return (214, 215, 214)

    def diffuser(x, y):
        distance = math.hypot(x - 31.5, y - 31.5)
        if distance > 30:
            return (226, 226, 224)
        ring = int(distance) % 6
        return (140, 142, 142) if ring < 2 else (228, 228, 226)

    def grey_drawers(x, y):
        local_y = y % 32
        if local_y < 2 or x < 2 or x > 125:
            return (88, 92, 98)
        return shade((124, 128, 134), noise.fbm(x / 20, y / 20) * 3)

    def wood_seat(x, y):
        distance = math.hypot(x - 63.5, y - 63.5)
        rings = math.sin(distance / 3 + noise.fbm(x / 20, y / 20) * 4) * 8
        return shade((206, 170, 112), rings)

    def emergency_box(x, y):
        edge = min(x, y, 127 - x, 175 - y)
        if edge < 4:
            return (200, 202, 204)
        if 110 < y < 160 and 14 < x < 113:
            cross_shape = (abs(x - 63) < 6 and abs(y - 135) < 18) or (abs(y - 135) < 6 and abs(x - 63) < 18)
            return (250, 250, 250) if cross_shape else (24, 150, 70)
        return shade((238, 238, 236), noise.fbm(x / 20, y / 20) * 3)

    def organ(base, vein):
        def pixel(x, y):
            veins = abs(noise.fbm(x / 14 + 4, y / 14)) < 0.03
            if veins:
                return vein
            return shade(base, noise.fbm(x / 10, y / 10) * 30)
        return pixel

    def paper(x, y):
        edge = min(x, y, 127 - x, 175 - y)
        if edge < 8:
            return (246, 246, 244)
        if y > 150 and 20 < x < 108:
            return (150, 152, 156)
        row = (y - 12) % 9
        if row < 2 and 14 < x < 112 - ((y // 9) * 17) % 40:
            return (120, 122, 126)
        return (246, 246, 244)

    def calculator(x, y):
        if 8 < x < 56 and 70 < y < 88:
            return (170, 180, 160)
        if 8 < x < 56 and 8 < y < 64 and (x - 8) % 10 < 7 and (y - 8) % 9 < 6:
            return (200, 200, 204) if y > 30 else (220, 120, 40) if x > 44 else (200, 200, 204)
        return (40, 42, 46)

    def cardboard(x, y):
        return shade((182, 146, 100), noise.fbm(x / 6, y / 30) * 10)

    write_png(OUT, "floor_grey.png", 512, 512, floor_grey)
    write_png(OUT, "lab_wall_tall.png", 256, 512, lab_wall_tall)
    write_png(OUT, "bench_white.png", 32, 32, flat((234, 236, 236)))
    write_png(OUT, "bench_cabinet.png", 128, 184, bench_cabinet)
    write_png(OUT, "handle_grey.png", 32, 32, flat((150, 154, 158), 6))
    write_png(OUT, "countertop.png", 256, 256, countertop)
    write_png(OUT, "splash_tiles.png", 256, 156, splash_tiles)
    write_png(OUT, "socket.png", 32, 32, socket)
    write_png(OUT, "knob_yellow.png", 16, 16, flat((222, 196, 40)))
    write_png(OUT, "knob_green.png", 16, 16, flat((40, 122, 62)))
    write_png(OUT, "bracket_blue.png", 16, 16, flat((34, 86, 192)))
    write_png(OUT, "glass.png", 32, 32, lambda x, y: (214, 234, 238, 64), alpha=True)
    write_png(OUT, "screen.png", 256, 192, screen)
    write_png(OUT, "led_clock.png", 128, 32, led_clock)
    write_png(OUT, "black.png", 16, 16, flat((28, 28, 30)))
    write_png(OUT, "ac_grille.png", 256, 64, ac_grille)
    write_png(OUT, "diffuser.png", 64, 64, diffuser)
    write_png(OUT, "window_glass.png", 32, 32, flat((214, 232, 246), 4))
    write_png(OUT, "grey_metal.png", 32, 32, flat((122, 126, 132)))
    write_png(OUT, "grey_drawers.png", 128, 128, grey_drawers)
    write_png(OUT, "dark_metal.png", 32, 32, flat((62, 66, 72)))
    write_png(OUT, "wood_seat.png", 128, 128, wood_seat)
    write_png(OUT, "black_metal.png", 16, 16, flat((34, 34, 36)))
    write_png(OUT, "emergency_box.png", 128, 176, emergency_box)
    write_png(OUT, "organ_red.png", 128, 128, organ((176, 58, 56), (60, 70, 170)))
    write_png(OUT, "organ_pink.png", 128, 128, organ((226, 150, 138), (190, 60, 60)))
    write_png(OUT, "shelf_cloth.png", 64, 64, flat((240, 240, 238), 5, 6))
    write_png(OUT, "paper.png", 128, 176, paper)
    write_png(OUT, "calculator.png", 64, 96, calculator)
    write_png(OUT, "plastic_white.png", 16, 16, flat((236, 232, 222)))
    write_png(OUT, "liquid.png", 16, 16, lambda x, y: (232, 220, 160, 200), alpha=True)
    write_png(OUT, "liquid_white.png", 16, 16, flat((240, 240, 236)))
    write_png(OUT, "cylinder_plastic.png", 16, 16, lambda x, y: (236, 230, 206, 150), alpha=True)
    write_png(OUT, "goggles.png", 16, 16, lambda x, y: (230, 240, 246, 90), alpha=True)
    write_png(OUT, "strip_yellow.png", 8, 8, flat((226, 196, 40)))
    write_png(OUT, "strip_purple.png", 8, 8, flat((110, 60, 150)))
    write_png(OUT, "cardboard.png", 64, 64, cardboard)
    make_prop_textures(noise, flat)


def make_prop_textures(noise, flat):
    def hood_label(x, y):
        if 6 <= x <= 120 and 6 <= y <= 25:
            if draw_text(FONT, "CHEMICAL", 32, 11, x, y, 2):
                return (250, 250, 250)
            return (196, 40, 36)
        return shade((236, 238, 238), noise.fbm(x / 12, y / 12) * 3)

    families = {
        "alkali": (232, 120, 100), "earth": (240, 190, 110), "transition": (240, 214, 150),
        "post": (180, 210, 170), "metalloid": (150, 200, 190), "nonmetal": (140, 190, 230),
        "halogen": (200, 170, 230), "noble": (230, 160, 200), "rare": (210, 200, 230), "empty": None,
    }

    def family(row, column):
        if row == 0:
            return "nonmetal" if column == 0 else ("noble" if column == 17 else "empty")
        if row in (1, 2) and 2 <= column <= 11:
            return "empty"
        if row >= 7:
            return "rare" if 2 <= column <= 16 else "empty"
        if column == 0:
            return "alkali"
        if column == 1:
            return "earth"
        if 2 <= column <= 11:
            return "transition"
        if column == 17:
            return "noble"
        if column == 16:
            return "halogen"
        boundary = column - 11
        if row + 1 < boundary:
            return "nonmetal"
        if row + 1 == boundary:
            return "metalloid"
        return "post"

    def periodic_table(x, y):
        border = min(x, y, 287 - x, 191 - y)
        if border < 5:
            return (40, 60, 110)
        if y > 166:
            return (40, 60, 110) if not (18 <= x <= 270 and 176 <= y <= 180) else (230, 230, 236)
        cell = 15
        column = (x - 9) // cell
        depth = 160 - y
        if 7 * cell <= depth < 7 * cell + 8:
            return (246, 246, 242)
        offset = 0 if depth < 7 * cell else 8
        row_from_top = (depth - offset) // cell
        if 0 <= column < 18 and 0 <= row_from_top < 9 and 160 - y - offset >= 0:
            name = family(row_from_top, column)
            color = families[name]
            local_x, local_y = (x - 9) % cell, (160 - y - offset) % cell
            if color and local_x > 0 and local_y > 0:
                if 4 <= local_x <= 10 and 5 <= local_y <= 9:
                    return shade(color, -90)
                return color
        return (246, 246, 242)

    write_png(OUT, "hood_white.png", 32, 32, flat((232, 234, 234), 3))
    write_png(OUT, "hood_interior.png", 64, 64, flat((196, 200, 202), 4, 16))
    write_png(OUT, "hood_label.png", 128, 32, hood_label)
    write_png(OUT, "periodic_table.png", 288, 192, periodic_table)


def wall_point(normal, along, out, y):
    if normal[0] != 0:
        wall_x = ROOM_X[0] if normal[0] > 0 else ROOM_X[1]
        return (wall_x + normal[0] * out, y, along)
    wall_z = ROOM_Z[0] if normal[2] > 0 else ROOM_Z[1]
    return (along, y, wall_z + normal[2] * out)


def wall_with_skirting(obj, normal, start, end, uv=(2.0, CEILING_HEIGHT)):
    obj.wall("wall", normal, start, end, 0, CEILING_HEIGHT, uv)
    center = add(((start[0] + end[0]) / 2, 0.04, (start[1] + end[1]) / 2), scale(normal, 0.007))
    obj.oriented_box("skirting", center, wall_right(normal), UP, (math.dist(start, end), 0.08, 0.014))


def bar_handle(obj, face_center, right, normal, length=0.13):
    obj.oriented_box("handle_grey", add(face_center, scale(normal, 0.028)), right, UP, (length, 0.014, 0.012))
    for side in (-1, 1):
        post = add(add(face_center, scale(right, side * (length / 2 - 0.012))), scale(normal, 0.014))
        obj.oriented_box("handle_grey", post, right, UP, (0.012, 0.012, 0.028))


def stool(obj, base, with_footrest=True):
    bx, by, bz = base
    seat = [(0.0, 0.62), (0.165, 0.62), (0.175, 0.632), (0.172, 0.65), (0.0, 0.652)]
    obj.lathe("wood_seat", base, seat, segments=24, cap_bottom=False)
    obj.cylinder("black_metal", (bx, by + 0.585, bz), (bx, by + 0.62, bz), 0.14, segments=20)
    for i in range(4):
        angle = math.pi / 4 + i * math.pi / 2
        top = (bx + math.cos(angle) * 0.12, by + 0.6, bz + math.sin(angle) * 0.12)
        foot = (bx + math.cos(angle) * 0.21, by + 0.01, bz + math.sin(angle) * 0.21)
        obj.cylinder("black_metal", top, foot, 0.012, segments=8)
        obj.cylinder("black", foot, (foot[0], by, foot[2]), 0.016, segments=8)
    if with_footrest:
        obj.torus("black_metal", (bx, by + 0.24, bz), 0.168, 0.008)


def bench(obj, normal):
    right = wall_right(normal)
    length = 2 * BENCH_HALF_LENGTH
    obj.oriented_box("bench_white", wall_point(normal, 0, 0.36, 0.43), right, UP, (length, 0.86, 0.72))
    obj.rect("bench_cabinet", wall_point(normal, 0, 0.7205, 0.43), right, UP, length, 0.86, uv=(MODULE, 0.86))
    obj.oriented_box("countertop", wall_point(normal, 0, BENCH_DEPTH / 2, COUNTER_HEIGHT - 0.015), right, UP, (length + 0.04, 0.03, BENCH_DEPTH))
    obj.rect("splash_tiles", wall_point(normal, 0, 0.003, 1.255), right, UP, length, 0.73, uv=(1.2, 0.73))
    obj.oriented_box("glass", wall_point(normal, 0, 0.15, 1.5), right, UP, (length, 0.01, 0.28))
    obj.oriented_box("bench_white", wall_point(normal, 0, 0.16, 1.71), right, UP, (length, 0.18, 0.32))
    obj.oriented_box("bracket_blue", wall_point(normal, 0, 0.322, 1.635), right, UP, (length, 0.03, 0.012))

    modules = int(length / MODULE)
    for i in range(modules):
        along = -BENCH_HALF_LENGTH + MODULE * (i + 0.5)
        along_point = lambda out, y: wall_point(normal, along, out, y)
        bar_handle(obj, along_point(0.7205, 0.76), right, normal)
        bar_handle(obj, along_point(0.7205, 0.58), right, normal)
        for offset in (-0.055, 0.055):
            socket_center = add(along_point(0.009, 1.04), scale(right, offset))
            obj.oriented_box("bench_white", socket_center, right, UP, (0.075, 0.075, 0.018), front_material="socket")
        if i % 2 == 0:
            tap_base = add(along_point(0.0, 1.3), scale(right, 0.15))
            tap_end = add(tap_base, scale(normal, 0.09))
            obj.cylinder("steel", tap_base, tap_end, 0.013, segments=10)
            obj.cylinder("knob_yellow", add(tap_base, scale(normal, 0.035)), add(tap_base, scale(normal, 0.055)), 0.024, segments=14)
            obj.cylinder("knob_green", add(tap_base, scale(normal, 0.06)), add(tap_base, scale(normal, 0.072)), 0.02, segments=14)
            obj.cylinder("steel", add(tap_end, (0, 0.005, 0)), add(tap_end, (0, -0.06, 0)), 0.006, segments=8)
        if i % 4 == 1:
            obj.oriented_box("steel", along_point(0.06, 0.97), right, UP, (0.3, 0.1, 0.1))
        if i % 2 == 0:
            obj.oriented_box("bracket_blue", along_point(0.14, 1.47), right, UP, (0.02, 0.06, 0.28))

    for along in (-4.2, -3.0, -1.8, -0.6, 0.6, 1.8, 3.0, 4.2):
        position = wall_point(normal, along, 1.05, 0.0)
        if math.isclose(abs(position[0]), SPECIAL_STOOL[0], abs_tol=0.01) and math.isclose(position[2], SPECIAL_STOOL[1]) and position[0] > 0:
            continue
        stool(obj, position)


def closed_door(obj, along, normal):
    right = wall_right(normal)
    base = wall_point(normal, along, 0.0, 0.0)
    obj.oriented_box("door_frame", add(add(base, scale(normal, 0.02)), (0, DOOR_HEIGHT / 2, 0)), right, UP, (1.0, DOOR_HEIGHT, 0.04), front_material="door")
    for side in (-1, 1):
        jamb = add(add(base, scale(right, side * 0.535)), scale(normal, 0.012))
        obj.oriented_box("door_frame", add(jamb, (0, DOOR_HEIGHT / 2 + 0.02, 0)), right, UP, (0.07, DOOR_HEIGHT + 0.04, 0.024))
    obj.oriented_box("door_frame", add(add(base, scale(normal, 0.012)), (0, DOOR_HEIGHT + 0.035, 0)), right, UP, (1.14, 0.07, 0.024))
    handle = add(add(base, scale(normal, 0.04)), add(scale(right, 0.41), (0, 1.02, 0)))
    obj.lever_handle("steel", handle, right, normal)


def fire_extinguisher(obj, base):
    body = [(0.0, 0.0), (0.07, 0.0), (0.077, 0.02), (0.077, 0.47), (0.062, 0.53), (0.03, 0.56), (0.0, 0.565)]
    obj.lathe("fire_red", base, body, segments=20, cap_bottom=False)
    head = add(base, (0, 0.56, 0))
    obj.cylinder("black", head, add(head, (0, 0.06, 0)), 0.02, segments=10)
    obj.oriented_box("black", add(head, (0.03, 0.07, 0)), (1, 0, 0), UP, (0.11, 0.015, 0.03))
    hose = [add(head, (-0.02, 0.04, 0)), add(base, (-0.07, 0.5, 0.0)), add(base, (-0.09, 0.3, 0.02)), add(base, (-0.088, 0.18, 0.03))]
    for start, end in zip(hose, hose[1:]):
        obj.cylinder("black", start, end, 0.009, segments=8)


def window_with_blind(obj, along, width):
    normal = (0, 0, -1)
    right = wall_right(normal)
    obj.rect("window_glass", wall_point(normal, along, 0.02, 1.0), right, UP, width, 0.14)
    obj.rect("blinds", wall_point(normal, along, 0.05, 1.86), right, UP, width, 1.6)
    obj.oriented_box("blind_bar", wall_point(normal, along, 0.05, 1.07), right, UP, (width + 0.02, 0.03, 0.03))
    obj.oriented_box("blind_bar", wall_point(normal, along, 0.06, 2.7), right, UP, (width + 0.1, 0.09, 0.09))
    obj.oriented_box("bench_white", wall_point(normal, along, 0.07, 0.91), right, UP, (width + 0.1, 0.04, 0.14))


def grey_drawer_cabinet(obj, along):
    normal = (0, 0, -1)
    right = wall_right(normal)
    obj.oriented_box("grey_metal", wall_point(normal, along, 0.26, 0.4), right, UP, (1.0, 0.8, 0.5), front_material="grey_drawers")
    for row in range(4):
        bar_handle(obj, wall_point(normal, along, 0.51, 0.1 + row * 0.2), right, normal, length=0.16)


def build_room():
    obj = ObjWriter(OUT, "room", MATERIALS)
    obj.floor("floor", ROOM_X, ROOM_Z, 0, (2.4, 2.4))
    x0, x1 = ROOM_X
    z0, z1 = ROOM_Z
    wall_with_skirting(obj, (0, 0, 1), (x0, z0), (x1, z0))
    wall_with_skirting(obj, (0, 0, -1), (x0, z1), (x1, z1))
    wall_with_skirting(obj, (1, 0, 0), (x0, z0), (x0, z1))
    wall_with_skirting(obj, (-1, 0, 0), (x1, z0), (x1, z1))

    bench(obj, (1, 0, 0))
    bench(obj, (-1, 0, 0))

    front = (0, 0, 1)
    right = wall_right(front)
    closed_door(obj, -2.4, front)
    obj.oriented_box("black", wall_point(front, -2.4, 0.025, 2.42), right, UP, (0.44, 0.12, 0.05), front_material="led_clock")
    obj.oriented_box("fixture_white", wall_point(front, 0.7, 0.06, 2.45), right, UP, (2.4, 0.1, 0.1))
    obj.rect("screen", wall_point(front, 0.7, 0.04, 1.68), right, UP, 2.2, 1.5)
    obj.oriented_box("black", wall_point(front, 0.7, 0.04, 0.92), right, UP, (2.2, 0.03, 0.03))
    for along in (-1.4, -0.25):
        start = wall_point(front, along, 0.0, 2.66)
        obj.cylinder("fire_red", start, add(start, (0, 0, 0.07)), 0.09, segments=20)
    fire_extinguisher(obj, wall_point(front, -1.55, 0.12, 0.0))

    side = (-1, 0, 0)
    side_right = wall_right(side)
    obj.oriented_box("bench_white", wall_point(side, -5.6, 0.06, 1.45), side_right, UP, (0.36, 0.5, 0.12), front_material="emergency_box")
    obj.oriented_box("fire_red", wall_point(side, -6.3, 0.05, 1.6), side_right, UP, (0.26, 0.32, 0.08))

    window_with_blind(obj, 0.05, 1.8)
    window_with_blind(obj, 1.95, 1.8)
    grey_drawer_cabinet(obj, 1.0)
    obj.save()


def build_ceiling():
    obj = ObjWriter(OUT, "ceiling", MATERIALS)
    obj.ceiling("plaster", ROOM_X, ROOM_Z, CEILING_HEIGHT, (2.0, 2.0))
    soffit_depth, soffit_bottom = 0.6, 2.55
    for side in (-1, 1):
        wall_x = ROOM_X[0] if side < 0 else ROOM_X[1]
        inner_x = wall_x - side * soffit_depth
        x_min, x_max = min(wall_x, inner_x), max(wall_x, inner_x)
        obj.box("plaster", (x_min, soffit_bottom, ROOM_Z[0]), (x_max, CEILING_HEIGHT, ROOM_Z[1]))
        z = ROOM_Z[0] + 1.0
        while z < ROOM_Z[1] - 0.5:
            center_x = (x_min + x_max) / 2
            obj.cylinder("diffuser", (center_x, soffit_bottom, z), (center_x, soffit_bottom - 0.006, z), 0.14, segments=24)
            z += 1.75
    obj.box("plaster", (ROOM_X[0] + soffit_depth, 2.7, -0.25), (ROOM_X[1] - soffit_depth, CEILING_HEIGHT, 0.25))

    for row_x in (-1.2, 1.2):
        for z in (-5.5, -3.5, -1.4, 1.4, 3.5, 5.5):
            obj.box("fixture_white", (row_x - 0.62, CEILING_HEIGHT - 0.09, z - 0.12), (row_x + 0.62, CEILING_HEIGHT, z + 0.12))
            obj.ceiling("tube_diffuser", (row_x - 0.58, row_x + 0.58), (z - 0.09, z + 0.09), CEILING_HEIGHT - 0.092)

    for (x, z, facing) in ((1.5, -2.4, (0, 0, 1)), (-1.5, 2.6, (0, 0, -1))):
        obj.box("fixture_white", (x - 0.5, 2.4, z - 0.27), (x + 0.5, 2.62, z + 0.27), front_material="ac_grille", facing=facing)
        for dx in (-0.4, 0.4):
            for dz in (-0.2, 0.2):
                obj.cylinder("steel", (x + dx, 2.62, z + dz), (x + dx, CEILING_HEIGHT, z + dz), 0.005, segments=6, caps=False)

    projector = (0.7, 2.62, -4.0)
    obj.box("fixture_white", add(projector, (-0.16, -0.06, -0.14)), add(projector, (0.16, 0.06, 0.14)))
    obj.cylinder("black", add(projector, (0.08, 0, -0.14)), add(projector, (0.08, 0, -0.18)), 0.035, segments=16)
    obj.cylinder("steel", add(projector, (0, 0.06, 0)), (projector[0], CEILING_HEIGHT, projector[2]), 0.02, segments=10)
    obj.cylinder("fixture_white", (0.0, CEILING_HEIGHT, 3.2), (0.0, CEILING_HEIGHT - 0.045, 3.2), 0.06, segments=16)
    obj.save()


def build_flask_stand():
    obj = ObjWriter(OUT, "flask_stand", MATERIALS)
    obj.box("bracket_blue", (-0.13, 0.0, -0.12), (0.13, 0.022, -0.095))
    for x in (-0.12, 0.12):
        obj.box("bracket_blue", (x - 0.013, 0.0, -0.12), (x + 0.013, 0.022, 0.13))
    obj.cylinder("steel", (0, 0.02, -0.108), (0, 0.66, -0.108), 0.006, segments=10)
    obj.box("bracket_blue", (-0.018, 0.33, -0.125), (0.018, 0.36, -0.09))
    obj.cylinder("steel", (0, 0.345, -0.095), (0, 0.345, -0.05), 0.004, segments=8)
    obj.torus("steel", (0, 0.345, 0), 0.05, 0.003)

    obj.cylinder("glass", (0, 0.17, 0), (0, 0.25, 0), 0.004, segments=10)
    obj.cylinder("plastic_white", (-0.022, 0.255, 0), (0.022, 0.255, 0), 0.009, segments=12)
    obj.box("fire_red", (0.022, 0.248, -0.004), (0.042, 0.262, 0.004))
    body = [(0.005, 0.262), (0.012, 0.272), (0.03, 0.3), (0.045, 0.34), (0.05, 0.37), (0.046, 0.4), (0.032, 0.425), (0.011, 0.44), (0.009, 0.465)]
    obj.lathe("glass", (0, 0, 0), body, segments=24, cap_bottom=False)
    obj.cylinder("plastic_white", (0, 0.462, 0), (0, 0.49, 0), 0.011, segments=12)
    obj.save()


def build_flask_liquid():
    obj = ObjWriter(OUT, "flask_liquid", MATERIALS)
    liquid = [(0.004, 0.27), (0.011, 0.275), (0.028, 0.302), (0.042, 0.34), (0.0, 0.341)]
    obj.lathe("liquid", (0, 0, 0), liquid, segments=24, cap_bottom=False)
    obj.save()


HOOD_WIDTH = 1.4
HOOD_DEPTH = 0.8
HOOD_TOP = 2.45
SASH_BOTTOM = 0.98
SASH_HEIGHT = 0.78
SASH_Z = HOOD_DEPTH - 0.07


def build_fume_hood():
    obj = ObjWriter(OUT, "fume_hood", MATERIALS)
    half_w = HOOD_WIDTH / 2
    obj.box("bench_white", (-half_w, 0.0, 0.0), (half_w, 0.86, HOOD_DEPTH - 0.02))
    obj.rect("bench_cabinet", (0, 0.43, HOOD_DEPTH - 0.0195), (1, 0, 0), UP, HOOD_WIDTH, 0.86, uv=(MODULE, 0.86))
    for x in (-0.35, 0.35):
        bar_handle(obj, (x, 0.76, HOOD_DEPTH - 0.0195), (1, 0, 0), (0, 0, 1))
    obj.box("countertop", (-half_w, 0.86, 0.0), (half_w, 0.89, HOOD_DEPTH))

    side = 0.07
    for x in (-half_w, half_w - side):
        obj.box("hood_white", (x, 0.89, 0.0), (x + side, HOOD_TOP, HOOD_DEPTH))
    obj.box("hood_interior", (-half_w + side, 0.89, 0.0), (half_w - side, HOOD_TOP, 0.04))
    obj.box("hood_white", (-half_w, SASH_BOTTOM + SASH_HEIGHT + 0.02, 0.0), (half_w, HOOD_TOP, HOOD_DEPTH))
    obj.box("hood_white", (-half_w, 2.02, HOOD_DEPTH - 0.02), (half_w, 2.3, HOOD_DEPTH + 0.01), front_material="hood_label")
    obj.box("hood_interior", (-half_w + side, 0.89, 0.04), (half_w - side, 0.91, HOOD_DEPTH - 0.1))
    obj.box("steel", (-half_w + side + 0.02, 0.95, 0.04), (half_w - side - 0.02, 0.97, 0.08))
    obj.box("steel", (-half_w + side + 0.02, 1.62, 0.04), (half_w - side - 0.02, 1.64, 0.08))

    lathe_beaker(obj, (-0.3, 0.91, 0.35), 0.045, 0.12, ("liquid_white", 0.07))
    lathe_beaker(obj, (-0.15, 0.91, 0.25), 0.03, 0.08)
    obj.box("steel", (0.15, 0.91, 0.2), (0.4, 0.93, 0.45))
    obj.cylinder("steel", (0.2, 0.93, 0.25), (0.2, 1.4, 0.25), 0.006, segments=10)
    obj.torus("steel", (0.29, 1.22, 0.25), 0.06, 0.004)
    body = [(0.005, 1.02), (0.03, 1.06), (0.05, 1.12), (0.05, 1.16), (0.03, 1.2), (0.01, 1.23), (0.01, 1.28)]
    obj.lathe("glass", (0.29, 0.0, 0.25), body, segments=20, cap_bottom=False)
    obj.cylinder("steel", (0.0, HOOD_TOP, 0.4), (0.0, 2.55, 0.4), 0.15, segments=20)
    obj.save()


def build_fume_hood_sash():
    obj = ObjWriter(OUT, "fume_hood_sash", MATERIALS)
    half_w = HOOD_WIDTH / 2 - 0.08
    top = SASH_BOTTOM + SASH_HEIGHT
    obj.box("glass", (-half_w, SASH_BOTTOM, SASH_Z - 0.006), (half_w, top, SASH_Z + 0.006))
    rail = 0.03
    obj.box("grey_metal", (-half_w, SASH_BOTTOM - rail, SASH_Z - 0.015), (half_w, SASH_BOTTOM + 0.02, SASH_Z + 0.015))
    obj.box("grey_metal", (-half_w, top - 0.02, SASH_Z - 0.012), (half_w, top + 0.01, SASH_Z + 0.012))
    for x in (-half_w, half_w - 0.025):
        obj.box("grey_metal", (x, SASH_BOTTOM - rail, SASH_Z - 0.012), (x + 0.025, top + 0.01, SASH_Z + 0.012))
    obj.cylinder("handle_grey", (-0.4, SASH_BOTTOM - 0.01, SASH_Z + 0.05), (0.4, SASH_BOTTOM - 0.01, SASH_Z + 0.05), 0.012, segments=10)
    for x in (-0.38, 0.38):
        obj.box("handle_grey", (x - 0.01, SASH_BOTTOM - 0.02, SASH_Z), (x + 0.01, SASH_BOTTOM, SASH_Z + 0.05))
    obj.save()


def build_periodic_poster():
    obj = ObjWriter(OUT, "periodic_poster", MATERIALS)
    width, height = 0.9, 0.6
    obj.box("plastic_white", (-width / 2, -height, 0.0), (width / 2, 0.0, 0.004), front_material="periodic_table", facing=(0, 0, 1))
    obj.cylinder("steel", (0.0, -0.02, -0.01), (0.0, -0.02, 0.012), 0.004, segments=8)
    obj.save()


def lathe_beaker(obj, base, radius, height, fill=None):
    outer = [(radius, 0.0), (radius, height), (radius + 0.003, height + 0.003)]
    obj.lathe("glass", base, outer, segments=24)
    if fill:
        material, level = fill
        obj.lathe(material, base, [(radius - 0.002, 0.002), (radius - 0.002, level), (0.0, level)], segments=24)


def build_bench_clutter():
    obj = ObjWriter(OUT, "bench_clutter", MATERIALS)
    obj.box("steel", (0.05, 0.0, -0.75), (0.3, 0.02, -0.72))
    obj.box("steel", (0.16, 0.0, -0.85), (0.19, 0.02, -0.62))
    obj.cylinder("steel", (0.175, 0.02, -0.735), (0.175, 0.55, -0.735), 0.006, segments=10)
    obj.box("bracket_blue", (0.155, 0.33, -0.75), (0.19, 0.36, -0.72))
    obj.torus("steel", (0.25, 0.345, -0.735), 0.05, 0.003)
    body = [(0.005, 0.262), (0.012, 0.272), (0.03, 0.3), (0.045, 0.34), (0.05, 0.37), (0.046, 0.4), (0.032, 0.425), (0.011, 0.44), (0.009, 0.465)]
    obj.lathe("glass", (0.25, 0, -0.735), body, segments=24, cap_bottom=False)
    obj.cylinder("glass", (0.25, 0.17, -0.735), (0.25, 0.26, -0.735), 0.004, segments=10)
    obj.cylinder("plastic_white", (0.228, 0.255, -0.735), (0.272, 0.255, -0.735), 0.009, segments=12)

    lathe_beaker(obj, (0.42, 0, 0.35), 0.04, 0.1, ("liquid_white", 0.06))
    lathe_beaker(obj, (0.3, 0, 0.12), 0.03, 0.075)
    lathe_beaker(obj, (0.55, 0, -0.3), 0.028, 0.07)

    for base, height in (((0.42, 0, -0.45), 0.24), ((0.48, 0, -0.2), 0.18)):
        obj.cylinder("cylinder_plastic", base, add(base, (0, 0.012, 0)), 0.035, segments=6)
        obj.cylinder("cylinder_plastic", add(base, (0, 0.012, 0)), add(base, (0, height, 0)), 0.013, segments=16, caps=False)

    funnel = [(0.007, 0.0), (0.007, 0.06), (0.02, 0.075), (0.055, 0.12), (0.058, 0.125)]
    obj.lathe("plastic_white", (0.2, 0, 0.5), funnel, segments=20)

    for (x, z, angle, size) in ((0.3, -0.05, 0.15, (0.21, 0.297)), (0.6, 0.6, -0.2, (0.21, 0.297)), (0.55, -0.95, 0.1, (0.21, 0.297))):
        right = (math.cos(angle), 0, -math.sin(angle))
        flat_up = (-math.sin(angle), 0, -math.cos(angle))
        obj.rect("paper", (x, 0.002 + 0.0005 * size[0], z), right, flat_up, size[0], size[1])

    obj.box("black", (0.26, 0.0, 0.62), (0.34, 0.014, 0.76))
    obj.rect("calculator", (0.3, 0.0145, 0.69), (1, 0, 0), (0, 0, -1), 0.08, 0.14)

    for i in range(9):
        angle = -0.9 + i * 0.225
        center = (0.62 + math.cos(angle) * 0.07, 0.03, 0.15 + math.sin(angle) * 0.07)
        tangent = (-math.sin(angle), 0, math.cos(angle))
        obj.oriented_box("goggles", center, tangent, UP, (0.018, 0.05, 0.003))
    obj.cylinder("black", (0.62 + math.cos(-0.9) * 0.07, 0.03, 0.15 + math.sin(-0.9) * 0.07), (0.5, 0.012, 0.08), 0.004, segments=6)
    obj.cylinder("black", (0.62 + math.cos(0.9) * 0.07, 0.03, 0.15 + math.sin(0.9) * 0.07), (0.5, 0.012, 0.22), 0.004, segments=6)

    for (x, z) in ((0.35, 0.3), (0.2, -0.3), (0.45, 0.75)):
        tissue = [(0.0, 0.0), (0.03, 0.004), (0.035, 0.015), (0.022, 0.03), (0.0, 0.034)]
        obj.lathe("shelf_cloth", (x, 0, z), tissue, segments=7)

    for i, material in enumerate(("strip_yellow", "strip_purple", "strip_yellow", "strip_purple")):
        obj.box(material, (0.36 + i * 0.012, 0.0, -0.62), (0.366 + i * 0.012, 0.002, -0.56))
    obj.cylinder("black", (0.45, 0.004, 0.9), (0.6, 0.004, 0.96), 0.004, segments=6)
    obj.save()


def build_glass_cabinet():
    obj = ObjWriter(OUT, "glass_cabinet", MATERIALS)
    width, height, depth = 1.5, 2.1, 0.5
    half_w, half_d = width / 2, depth / 2
    obj.box("dark_metal", (-half_w, 0.0, -half_d), (half_w, height, -half_d + 0.02))
    obj.box("dark_metal", (-half_w, 0.0, -half_d), (-half_w + 0.03, height, half_d))
    obj.box("dark_metal", (half_w - 0.03, 0.0, -half_d), (half_w, height, half_d))
    obj.box("dark_metal", (-half_w, height - 0.04, -half_d), (half_w, height, half_d))
    obj.box("dark_metal", (-half_w, 0.0, -half_d), (half_w, 0.08, half_d))
    for y in (0.5, 0.98, 1.46):
        obj.box("dark_metal", (-half_w + 0.03, y - 0.02, -half_d + 0.02), (half_w - 0.03, y, half_d - 0.06))
        obj.box("shelf_cloth", (-half_w + 0.05, y, -half_d + 0.04), (half_w - 0.05, y + 0.005, half_d - 0.08))

    for index, door_x in enumerate((-half_w / 2, half_w / 2)):
        z = half_d - 0.02 - index * 0.025
        obj.box("glass", (door_x - 0.38, 0.09, z - 0.005), (door_x + 0.38, height - 0.05, z + 0.005))
        for edge_x in (door_x - 0.37, door_x + 0.37):
            obj.box("dark_metal", (edge_x - 0.012, 0.09, z - 0.008), (edge_x + 0.012, height - 0.05, z + 0.008))
        for edge_y in (0.1, height - 0.06):
            obj.box("dark_metal", (door_x - 0.38, edge_y - 0.012, z - 0.008), (door_x + 0.38, edge_y + 0.012, z + 0.008))
        handle_x = door_x + (0.3 if index == 0 else -0.3)
        obj.box("black", (handle_x - 0.012, 0.9, z + 0.008), (handle_x + 0.012, 1.15, z + 0.02))

    def organ_blob(material, center, radius, height):
        profile = [(0.0, 0.0), (radius * 0.7, height * 0.08), (radius, height * 0.4), (radius * 0.8, height * 0.8), (0.0, height)]
        obj.lathe(material, center, profile, segments=12)

    for i, x in enumerate((-0.55, -0.3, -0.05, 0.25, 0.5)):
        organ_blob("organ_pink" if i % 2 else "organ_red", (x, 1.465, 0.0), 0.09, 0.08)
    for i, x in enumerate((-0.55, -0.25, 0.1, 0.42)):
        organ_blob("organ_red" if i % 2 else "organ_pink", (x, 0.985, -0.02), 0.1, 0.16)
    obj.box("paper", (0.3, 1.465, -0.15), (0.62, 1.48, 0.1))
    obj.box("shelf_cloth", (-0.6, 0.505, -0.15), (-0.05, 0.62, 0.12))
    obj.box("cardboard", (0.25, 0.08, -0.15), (0.45, 0.3, 0.1))
    obj.box("cardboard", (0.48, 0.08, -0.12), (0.65, 0.22, 0.08))
    obj.box("paper", (-0.6, 1.95, -0.15), (-0.1, 1.98, 0.12))
    obj.save()


def build_stool():
    obj = ObjWriter(OUT, "stool", MATERIALS)
    stool(obj, (0.0, 0.0, 0.0))
    obj.save()


def build_skeleton_stand():
    obj = ObjWriter(OUT, "skeleton_stand", MATERIALS)
    pole_z = -0.17
    hub = (0.0, 0.07, pole_z)
    obj.cylinder("black_metal", (0.0, 0.04, pole_z), (0.0, 0.11, pole_z), 0.035, segments=16)
    for i in range(5):
        angle = math.pi / 2 + i * 2 * math.pi / 5
        tip = (math.cos(angle) * 0.3, 0.06, pole_z + math.sin(angle) * 0.3)
        obj.cylinder("black_metal", hub, tip, 0.014, segments=8)
        obj.cylinder("black", (tip[0], 0.055, tip[2]), (tip[0], 0.0, tip[2]), 0.022, segments=10)
    top = 1.86
    obj.cylinder("steel", (0.0, 0.11, pole_z), (0.0, top, pole_z), 0.012, segments=12)
    obj.cylinder("steel", (0.0, top, pole_z), (0.0, top, -0.005), 0.01, segments=10)
    obj.cylinder("steel", (0.0, top, -0.005), (0.0, 1.765, -0.005), 0.006, segments=8)
    obj.cylinder("steel", (0.0, 0.98, pole_z), (0.0, 0.98, -0.07), 0.009, segments=10)
    obj.cylinder("black_metal", (0.0, 0.98, -0.085), (0.0, 0.98, -0.06), 0.02, segments=12)
    obj.save()


def build_display_base():
    obj = ObjWriter(OUT, "display_base", MATERIALS)
    obj.box("black", (-0.19, 0.0, -0.15), (0.19, 0.025, 0.15))
    obj.box("black_metal", (-0.18, 0.025, -0.14), (0.18, 0.03, 0.14))
    obj.save()


def build_ceiling_and_props():
    build_ceiling()
    build_flask_stand()
    build_flask_liquid()
    build_fume_hood()
    build_fume_hood_sash()
    build_periodic_poster()
    build_bench_clutter()
    build_glass_cabinet()
    build_stool()
    build_skeleton_stand()
    build_display_base()


if __name__ == "__main__":
    make_textures()
    build_room()
    build_ceiling_and_props()
    print("Scene 2 written to", OUT)
