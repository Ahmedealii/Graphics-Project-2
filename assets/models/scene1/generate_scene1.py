import math
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from gen_common import FONT, UP, Noise, ObjWriter, add, draw_text, mix, neg, scale, shade, wall_right, write_png

OUT = os.path.dirname(os.path.abspath(__file__))

CEILING_HEIGHT = 2.8
DOOR_HEIGHT = 2.1
HALL_X = (-10.0, 12.0)
HALL_Z = (-1.3, 1.3)
LAB_X = (-5.0, 5.0)
LAB_Z = (-9.3, -1.4)
DOORWAY_X = (-0.6, 0.6)
NORTH_BRANCH_X = (7.5, 9.9)
NORTH_BRANCH_END_Z = -5.5
NORTH_TURN_Z = (-5.5, -3.1)
NORTH_TURN_END_X = 15.0
SOUTH_BRANCH_X = (-4.4, -2.0)
SOUTH_BRANCH_END_Z = 5.5
SOUTH_TURN_Z = (3.1, 5.5)
SOUTH_TURN_END_X = -9.0

FLOOR_UV = (2.4, 2.4)
HALL_WALL_UV = (1.2, CEILING_HEIGHT)
LAB_WALL_UV = (2.0, CEILING_HEIGHT)
CEILING_TILE_UV = (0.6, 0.6)

DESK_ROWS_Z = (-8.0, -5.9, -3.8)
DESK_DEPTH = 0.7
DESK_HEIGHT = 0.74
SEAT_WIDTH = 1.2
SEATS_PER_SIDE = 3
AISLE_HALF_WIDTH = 0.75
CHAIR_BEHIND_DESK = 0.62
INTERACTIVE_CHAIR_SEAT = (1.35, -3.8)
FREE_MONITOR_SEAT = (-1.35, -3.8)

MATERIALS = {
    "floor": "floor_tile.png",
    "hallway_wall": "hallway_wall.png",
    "lab_wall": "lab_wall.png",
    "ceiling_tile": "ceiling_tile.png",
    "lab_ceiling": "lab_ceiling.png",
    "light_panel": "light_panel.png",
    "tube_diffuser": "tube_diffuser.png",
    "fixture_white": "fixture_white.png",
    "skirting": "skirting.png",
    "lab_skirting": "lab_skirting.png",
    "door": "door.png",
    "door_frame": "door_frame.png",
    "steel": "steel.png",
    "fire_red": "fire_red.png",
    "fire_box_front": "fire_box_front.png",
    "poster_salmon": "poster_salmon.png",
    "poster_paper": "poster_paper.png",
    "blinds": "blinds.png",
    "blind_bar": "blind_bar.png",
    "exit_sign": "exit_sign.png",
    "cctv_dome": "cctv_dome.png",
    "door_blue": "door_blue.png",
    "vision_frame": "vision_frame.png",
    "glass": "glass.png",
    "dark_wall": "dark_wall.png",
    "dark_floor": "dark_floor.png",
    "desk_wood": "desk_wood.png",
    "frame_grey": "frame_grey.png",
    "plastic_black": "plastic_black.png",
    "monitor_screen": "monitor_screen.png",
    "keyboard": "keyboard.png",
    "pc_front": "pc_front.png",
    "pc_case": "pc_case.png",
    "chair_wood": "chair_wood.png",
    "chair_frame": "chair_frame.png",
    "whiteboard": "whiteboard.png",
    "alu_frame": "alu_frame.png",
    "marker_blue": "marker_blue.png",
    "exam_paper": "exam_paper.png",
    "paper_stack": "paper_stack.png",
    "shelf_wood": "shelf_wood.png",
    "book_spines": "book_spines.png",
    "book_spines_dark": "book_spines_dark.png",
}


def vertical_occlusion(y_pixel, height_pixels, wall_height):
    meters = y_pixel / height_pixels * wall_height
    darkening = 0.0
    if meters < 0.4:
        darkening += (0.4 - meters) / 0.4 * 16
    if meters > wall_height - 0.2:
        darkening += (meters - (wall_height - 0.2)) / 0.2 * 9
    return -darkening


def make_textures():
    noise = Noise(21)

    tile_tints = Noise(5, grid=4)

    def floor_tile(x, y):
        tile_x, tile_y = x // 128, y // 128
        local_x, local_y = x % 128, y % 128
        if local_x < 3 or local_y < 3:
            return (166, 162, 156)
        if local_x == 3 or local_y == 3:
            return (186, 182, 176)
        tint = tile_tints.values[tile_y][tile_x] * 5
        mottle = noise.fbm(x / 40, y / 40) * 9
        speck = -22 if noise.speck(x, y) > 0.985 else (8 if noise.speck(x, y) < 0.01 else 0)
        return shade((204, 200, 192), tint + mottle + speck)

    def hallway_wall(x, y):
        ao = vertical_occlusion(y, 512, CEILING_HEIGHT)
        if x < 3:
            return shade((118, 128, 136), ao)
        if x == 3:
            return shade((198, 206, 212), ao)
        sheen = 7 * math.sin((x - 3) / 253 * math.pi)
        grain = noise.fbm(x / 60, y / 90) * 4
        return shade((164, 176, 184), sheen + grain + ao)

    def lab_wall(x, y):
        ao = vertical_occlusion(y, 512, CEILING_HEIGHT)
        grain = noise.fbm(x / 50, y / 50) * 3
        return shade((236, 236, 232), grain + ao)

    def ceiling_tile(x, y):
        if x < 4 or y < 4:
            return (212, 214, 216) if (x >= 2 and y >= 2) else (176, 178, 182)
        pin = -26 if noise.speck(x * 3, y * 5) > 0.97 else 0
        grain = noise.fbm(x / 12, y / 12) * 5
        return shade((238, 238, 236), pin + grain)

    def lab_ceiling(x, y):
        return shade((243, 243, 241), noise.fbm(x / 60, y / 60) * 3)

    def light_panel(x, y):
        edge = min(x, y, 127 - x, 127 - y)
        if edge < 6:
            return (220, 222, 224) if edge > 1 else (180, 182, 186)
        glow = 255 - ((x - 64) ** 2 + (y - 64) ** 2) / 4096 * 10
        prism = -6 if (x % 4 == 0 and y % 4 == 0) else 0
        return (glow + prism, glow + prism, glow - 4 + prism)

    def tube_diffuser(x, y):
        if x < 3 or x > 124 or y < 3 or y > 28:
            return (214, 216, 218)
        louvre = -10 if x % 12 == 0 else 0
        return (254 + louvre, 254 + louvre, 248 + louvre)

    def flat(color, amount=2):
        return lambda x, y: shade(color, noise.fbm(x / 10, y / 10) * amount)

    def door(x, y):
        edge = min(x, 255 - x, 511 - y)
        rim = -10 if edge < 4 else 0
        if y < 120:
            brushed = noise.fbm(x / 80, y / 2) * 8
            line = -18 if y == 119 else 0
            return shade((178, 182, 186), brushed + line + rim)
        grain = noise.fbm(x / 70, y / 120) * 3
        return shade((198, 204, 208), grain + rim)

    def steel(x, y):
        gradient = (y / 31) * 30
        return shade((168, 172, 176), gradient + noise.fbm(x / 4, y / 20) * 6)

    def fire_box_front(x, y):
        edge = min(x, y, 127 - x, 175 - y)
        if edge < 8:
            return shade((150, 18, 20), 6 if edge < 3 else 0)
        if 22 <= x <= 105 and 118 <= y <= 150:
            if draw_text(FONT, "FIRE", 34, 126, x, y, 4):
                return (200, 24, 26)
            return (244, 244, 240)
        if 20 <= x <= 107 and 18 <= y <= 104:
            highlight = 30 if abs((x - y) - 10) < 6 else 0
            return shade((184, 26, 28), highlight)
        return (206, 34, 36)

    def poster(background, header, accent):
        def pixel(x, y):
            if x < 10 or x > 245 or y < 10 or y > 341:
                return (244, 243, 238)
            if y > 300:
                if draw_text(FONT, "BI", 30, 312, x, y, 5):
                    return (250, 250, 250)
                return header
            if 150 < x < 232 and 170 < y < 280:
                return mix(accent, (255, 255, 255), noise.fbm(x / 20, y / 20) * 0.5 + 0.3)
            row = (y - 20) // 16
            line_end = 140 - (row * 37) % 60
            if (y - 20) % 16 < 5 and 22 < x < line_end:
                return (110, 112, 118)
            if (y - 20) % 16 < 5 and 160 < x < 232 and y < 150:
                return (130, 132, 140)
            return background
        return pixel

    def blinds(x, y):
        weave = noise.fbm(x / 2, y / 40) * 4
        seam = -9 if y % 24 == 0 else 0
        return shade((108, 111, 116), weave + seam)

    def exit_sign(x, y):
        edge = min(x, y, 127 - x, 63 - y)
        if edge < 3:
            return (210, 214, 216)
        man = [
            "......##........",
            "......##........",
            "....#####.......",
            "...#.###.#......",
            "..#..###..#.....",
            ".....###...#....",
            ".....#..#.......",
            "....#....#......",
            "...#......#.....",
            "..#........#....",
        ]
        mx, my = (x - 12) // 3, (54 - y) // 3
        if 0 <= my < len(man) and 0 <= mx < 16 and man[my][mx] == "#":
            return (248, 255, 248)
        if 70 <= x <= 112 and 26 <= y <= 38 and (y >= 30 and y <= 34 or x > 100 - abs(y - 32)):
            return (248, 255, 248)
        if draw_text(FONT, "EXIT", 66, 8, x, y, 3):
            return (248, 255, 248)
        return (22, 158, 74)

    def cctv(x, y):
        return shade((44, 46, 52), noise.fbm(x / 8, y / 8) * 8)

    def desk_wood(x, y):
        grain = noise.fbm(x / 90, y / 3) * 16 + math.sin(x / 7 + noise.fbm(x / 40, y / 6) * 6) * 3
        edge = -14 if y < 2 or y > 61 else 0
        return shade((206, 156, 98), grain + edge)

    def monitor_screen(x, y):
        edge = min(x, y, 127 - x, 103 - y)
        if edge < 3:
            return (26, 27, 30)
        glare = max(0.0, 1.0 - abs((x - y * 1.2) - 30) / 40) * 10
        return shade((16, 18, 22), glare + noise.fbm(x / 20, y / 20) * 2)

    def keyboard(x, y):
        if x < 6 or y < 6 or x > 249 or y > 89:
            return (30, 31, 34)
        column, row = (x - 6) % 16, (y - 6) % 17
        if column < 2 or row < 2:
            return (22, 23, 26)
        if (y - 6) // 17 == 0 and 70 < x < 190:
            return (52, 54, 58)
        return shade((48, 50, 54), 6 if row > 12 else 0)

    def pc_front(x, y):
        edge = min(x, y, 63 - x, 143 - y)
        if edge < 2:
            return (150, 152, 156)
        for bay_top in (132, 118):
            if 8 <= x <= 55 and bay_top - 11 <= y <= bay_top:
                return (176, 178, 182) if y not in (bay_top, bay_top - 11) else (128, 130, 134)
        if (x - 32) ** 2 + (y - 92) ** 2 < 25:
            return (70, 72, 78) if (x - 32) ** 2 + (y - 92) ** 2 > 9 else (110, 200, 120)
        if 22 <= x <= 42 and y in range(70, 76):
            return (40, 42, 46) if x not in (31, 32, 33) else (196, 198, 200)
        vent = -18 if y < 46 and y % 4 == 0 and 8 < x < 56 else 0
        return shade((198, 200, 203), vent + noise.fbm(x / 10, y / 10) * 3)

    def chair_wood(x, y):
        grain = noise.fbm(x / 70, y / 4) * 14 + math.sin(y / 5 + noise.fbm(x / 30, y / 8) * 5) * 3
        return shade((214, 150, 82), grain)

    write_png(OUT, "desk_wood.png", 256, 64, desk_wood)
    write_png(OUT, "frame_grey.png", 32, 32, flat((170, 174, 178), 4))
    write_png(OUT, "plastic_black.png", 32, 32, flat((30, 31, 34), 4))
    write_png(OUT, "monitor_screen.png", 128, 104, monitor_screen)
    write_png(OUT, "keyboard.png", 256, 96, keyboard)
    write_png(OUT, "pc_front.png", 64, 144, pc_front)
    write_png(OUT, "pc_case.png", 32, 32, flat((182, 184, 188), 4))
    write_png(OUT, "chair_wood.png", 128, 128, chair_wood)
    write_png(OUT, "chair_frame.png", 32, 32, flat((58, 60, 64), 4))
    write_png(OUT, "floor_tile.png", 512, 512, floor_tile)
    write_png(OUT, "hallway_wall.png", 256, 512, hallway_wall)
    write_png(OUT, "lab_wall.png", 256, 512, lab_wall)
    write_png(OUT, "ceiling_tile.png", 128, 128, ceiling_tile)
    write_png(OUT, "lab_ceiling.png", 256, 256, lab_ceiling)
    write_png(OUT, "light_panel.png", 128, 128, light_panel)
    write_png(OUT, "tube_diffuser.png", 128, 32, tube_diffuser)
    write_png(OUT, "fixture_white.png", 32, 32, flat((236, 237, 238)))
    write_png(OUT, "skirting.png", 32, 32, flat((92, 96, 102)))
    write_png(OUT, "lab_skirting.png", 32, 32, flat((146, 148, 152)))
    write_png(OUT, "door.png", 256, 512, door)
    write_png(OUT, "door_frame.png", 64, 64, flat((84, 90, 96), 4))
    write_png(OUT, "steel.png", 32, 32, steel)
    write_png(OUT, "fire_red.png", 32, 32, flat((190, 28, 30), 4))
    write_png(OUT, "fire_box_front.png", 128, 176, fire_box_front)
    write_png(OUT, "poster_salmon.png", 256, 352, poster((238, 170, 148), (86, 148, 70), (96, 156, 78)))
    write_png(OUT, "poster_paper.png", 256, 352, poster((246, 246, 242), (64, 104, 168), (120, 160, 200)))
    write_png(OUT, "blinds.png", 256, 256, blinds)
    write_png(OUT, "blind_bar.png", 32, 32, flat((78, 80, 86)))
    write_png(OUT, "exit_sign.png", 128, 64, exit_sign)
    write_png(OUT, "cctv_dome.png", 32, 32, cctv)
    write_png(OUT, "door_blue.png", 64, 64, flat((66, 98, 150), 4))
    write_png(OUT, "vision_frame.png", 32, 32, flat((206, 196, 168), 4))
    write_png(OUT, "glass.png", 16, 16, lambda x, y: (205, 225, 235, 55), alpha=True)
    write_png(OUT, "dark_wall.png", 64, 64, flat((50, 55, 64), 6))
    write_png(OUT, "dark_floor.png", 64, 64, flat((40, 42, 46), 5))
    make_prop_textures(noise, flat)


def make_prop_textures(noise, flat):
    marker_blue = (36, 70, 168)
    marker_red = (186, 36, 40)

    def whiteboard(x, y):
        ghost = max(0.0, noise.fbm(x / 60 + 3, y / 30)) * 14
        base = shade((246, 247, 246), -ghost)
        if draw_text(FONT, "BI LAB", 30, 196, x, y, 7):
            return marker_blue
        if 30 <= x <= 196 and 186 <= y <= 189:
            return marker_red
        if draw_text(FONT, "2026", 380, 210, x, y, 5):
            return marker_red
        curve_y = 110 + 40 * math.sin((x - 250) / 32)
        if 250 <= x <= 470 and abs(y - curve_y) < 2.2:
            return marker_blue
        if (x == 250 and 60 <= y <= 165) or (y == 70 and 250 <= x <= 470):
            return (40, 40, 44)
        for row in range(5):
            line_y = 150 - row * 26
            line_end = 200 - (row * 37) % 70
            if 30 <= x <= line_end and abs(y - line_y) < 2 and (x // 9) % 4 != 3:
                return (40, 40, 44) if row % 2 else marker_blue
        return base

    def exam_paper(x, y):
        if 10 <= x <= 117 and 150 <= y <= 166:
            if draw_text(FONT, "EXAM", 44, 153, x, y, 2):
                return (30, 30, 34)
            return (226, 226, 222)
        if 10 <= x <= 117 and 140 <= y <= 141:
            return (60, 60, 64)
        row = (y - 10) % 8
        line_end = 112 - ((y // 8) * 23) % 50
        if y < 132 and row < 2 and 12 < x < line_end:
            return (96, 98, 104)
        return (248, 248, 245)

    def paper_stack(x, y):
        return (240, 240, 236) if y % 3 else (214, 214, 208)

    def shelf_wood(x, y):
        grain = noise.fbm(x / 80, y / 4) * 12 + math.sin(y / 4 + noise.fbm(x / 30, y / 10) * 4) * 3
        return shade((150, 112, 74), grain)

    def spines(palette, seed):
        widths = []
        position = 0
        index = seed
        while position < 256:
            width = 12 + (index * 7) % 15
            widths.append((position, position + width, palette[index % len(palette)], (index * 5) % 11))
            position += width
            index += 3

        def pixel(x, y):
            for start, end, color, inset in widths:
                if start <= x < end:
                    if y > 127 - inset:
                        return (40, 32, 26)
                    if x in (start, end - 1):
                        return shade(color, -40)
                    if 96 - inset <= y <= 104 - inset or 20 <= y <= 24:
                        return shade(color, 60)
                    return shade(color, noise.fbm(x / 6, y / 30) * 10)
            return (40, 32, 26)
        return pixel

    write_png(OUT, "whiteboard.png", 512, 256, whiteboard)
    write_png(OUT, "alu_frame.png", 32, 32, flat((188, 190, 194), 4))
    write_png(OUT, "marker_blue.png", 16, 16, flat((40, 74, 170), 4))
    write_png(OUT, "exam_paper.png", 128, 176, exam_paper)
    write_png(OUT, "paper_stack.png", 32, 32, paper_stack)
    write_png(OUT, "shelf_wood.png", 128, 128, shelf_wood)
    write_png(OUT, "book_spines.png", 256, 128, spines([(150, 40, 40), (40, 80, 140), (210, 170, 60), (60, 120, 70), (220, 220, 210), (90, 50, 110)], 1))
    write_png(OUT, "book_spines_dark.png", 256, 128, spines([(60, 40, 30), (30, 60, 90), (120, 30, 30), (200, 200, 190), (30, 90, 60)], 4))


DOOR_WIDTH = 1.0


def wall_piece(obj, material, skirting, normal, start, end, uv, bottom, top):
    obj.wall(material, normal, start, end, bottom, top, uv)
    if bottom == 0.0 and skirting:
        length = math.dist(start, end)
        center = ((start[0] + end[0]) / 2, 0.04, (start[1] + end[1]) / 2)
        center = add(center, scale(normal, 0.007))
        obj.oriented_box(skirting, center, wall_right(normal), UP, (length, 0.08, 0.014))


def wall_segment(obj, material, skirting, normal, start, end, uv, bottom=0.0, top=CEILING_HEIGHT, doors=()):
    length = math.dist(start, end)
    direction = ((end[0] - start[0]) / length, (end[1] - start[1]) / length)

    def point(distance):
        return (start[0] + direction[0] * distance, start[1] + direction[1] * distance)

    openings = sorted((door[0] - start[0]) * direction[0] + (door[1] - start[1]) * direction[1] for door in doors)
    cursor = 0.0
    for center in openings:
        left, right = center - DOOR_WIDTH / 2, center + DOOR_WIDTH / 2
        wall_piece(obj, material, skirting, normal, point(cursor), point(left), uv, bottom, top)
        wall_piece(obj, material, skirting, normal, point(left), point(right), uv, DOOR_HEIGHT, top)
        cursor = right
    wall_piece(obj, material, skirting, normal, point(cursor), point(length), uv, bottom, top)


def hallway_wall(obj, normal, start, end, **kwargs):
    wall_segment(obj, "hallway_wall", "skirting", normal, start, end, HALL_WALL_UV, **kwargs)


def lab_wall(obj, normal, start, end, **kwargs):
    wall_segment(obj, "lab_wall", "lab_skirting", normal, start, end, LAB_WALL_UV, **kwargs)


def door_casing(obj, opening_center, normal, half_width, top):
    right = wall_right(normal)
    for side in (-1, 1):
        center = add(add(opening_center, scale(right, side * (half_width + 0.035))), scale(normal, 0.012))
        obj.oriented_box("door_frame", (center[0], top / 2 + 0.02, center[2]), right, UP, (0.07, top + 0.04, 0.024))
    head = add(opening_center, scale(normal, 0.012))
    obj.oriented_box("door_frame", (head[0], top + 0.035, head[2]), right, UP, (2 * half_width + 0.14, 0.07, 0.024))


def door_leaf(obj, bottom_center, right, normal, width=DOOR_WIDTH, height=DOOR_HEIGHT, thickness=0.04):
    panel_left, panel_right, panel_bottom, panel_top = 0.12, 0.32, 1.15, 1.85
    half = width / 2

    def at(u, v):
        return add(add(bottom_center, scale(right, u)), (0, v, 0))

    for u0, u1, v0, v1 in ((-half, panel_left, 0, height), (panel_right, half, 0, height),
                           (panel_left, panel_right, 0, panel_bottom), (panel_left, panel_right, panel_top, height)):
        obj.oriented_box("door_blue", at((u0 + u1) / 2, (v0 + v1) / 2), right, UP, (u1 - u0, v1 - v0, thickness))

    panel_center_u, panel_center_v = (panel_left + panel_right) / 2, (panel_bottom + panel_top) / 2
    panel_width, panel_height = panel_right - panel_left, panel_top - panel_bottom
    obj.oriented_box("glass", at(panel_center_u, panel_center_v), right, UP, (panel_width, panel_height, 0.006))
    for side in (1, -1):
        offset = scale(normal, side * (thickness / 2 + 0.004))
        for u in (panel_left - 0.015, panel_right + 0.015):
            obj.oriented_box("vision_frame", add(at(u, panel_center_v), offset), right, UP, (0.03, panel_height + 0.06, 0.008))
        for v in (panel_bottom - 0.015, panel_top + 0.015):
            obj.oriented_box("vision_frame", add(at(panel_center_u, v), offset), right, UP, (panel_width + 0.06, 0.03, 0.008))

    front_face = add(at(half - 0.09, 1.02), scale(normal, thickness / 2))
    obj.lever_handle("steel", front_face, right, normal, toward_center=-1)
    back_face = add(at(half - 0.09, 1.02), scale(normal, -thickness / 2))
    obj.lever_handle("steel", back_face, neg(right), neg(normal), toward_center=1)


def dark_room_behind(obj, base, normal):
    right = wall_right(normal)
    back = neg(normal)
    depth, half_width, height = 1.6, 1.0, 2.6
    far = add(base, scale(back, depth))

    def ground(point):
        return (point[0], point[2])

    left_near, right_near = add(base, scale(right, -half_width)), add(base, scale(right, half_width))
    left_far, right_far = add(far, scale(right, -half_width)), add(far, scale(right, half_width))
    obj.wall("dark_wall", normal, ground(left_far), ground(right_far), 0, height)
    obj.wall("dark_wall", right, ground(left_near), ground(left_far), 0, height)
    obj.wall("dark_wall", neg(right), ground(right_near), ground(right_far), 0, height)
    center = add(base, scale(back, depth / 2))
    obj.rect("dark_floor", center, right, back, 2 * half_width, depth)
    obj.rect("dark_wall", add(center, (0, height, 0)), right, normal, 2 * half_width, depth)
    desk = add(add(base, scale(back, depth - 0.4)), scale(right, -0.3))
    obj.oriented_box("dark_floor", add(desk, (0, 0.74, 0)), right, UP, (1.2, 0.04, 0.6))
    for side in (-0.55, 0.55):
        obj.oriented_box("dark_floor", add(add(desk, scale(right, side)), (0, 0.36, 0)), right, UP, (0.04, 0.72, 0.56))


def closed_door(obj, wall_point, normal):
    right = wall_right(normal)
    base = (wall_point[0], 0.0, wall_point[1])
    door_leaf(obj, base, right, normal)
    door_casing(obj, base, normal, 0.5, DOOR_HEIGHT)
    dark_room_behind(obj, base, normal)


def fire_box(obj, wall_point, normal):
    right = wall_right(normal)
    center = add((wall_point[0], 1.45, wall_point[1]), scale(normal, 0.075))
    obj.oriented_box("fire_red", center, right, UP, (0.42, 0.58, 0.15), front_material="fire_box_front")


def alarm_bell(obj, wall_point, normal):
    start = (wall_point[0], 2.45, wall_point[1])
    obj.cylinder("fire_red", start, add(start, scale(normal, 0.07)), 0.09, segments=20)


def poster(obj, material, wall_point, normal):
    center = add((wall_point[0], 1.6, wall_point[1]), scale(normal, 0.006))
    obj.rect(material, center, wall_right(normal), UP, 0.8, 1.1)


def window_with_blind(obj, wall_point, normal, width):
    right = wall_right(normal)
    base = (wall_point[0], 0.0, wall_point[1])
    obj.rect("blinds", add(add(base, (0, 1.72, 0)), scale(normal, 0.05)), right, UP, width, 1.56)
    obj.oriented_box("blind_bar", add(add(base, (0, 0.95, 0)), scale(normal, 0.05)), right, UP, (width + 0.02, 0.03, 0.03))
    obj.oriented_box("blind_bar", add(add(base, (0, 2.53, 0)), scale(normal, 0.06)), right, UP, (width + 0.1, 0.09, 0.09))
    obj.oriented_box("lab_wall", add(add(base, (0, 0.88, 0)), scale(normal, 0.07)), right, UP, (width + 0.1, 0.04, 0.14))


def build_floor_and_walls(obj):
    for x_range, z_range in (
        (HALL_X, HALL_Z),
        (LAB_X, LAB_Z),
        (DOORWAY_X, (LAB_Z[1], HALL_Z[0])),
        (NORTH_BRANCH_X, (NORTH_BRANCH_END_Z, HALL_Z[0])),
        ((NORTH_BRANCH_X[1], NORTH_TURN_END_X), NORTH_TURN_Z),
        (SOUTH_BRANCH_X, (HALL_Z[1], SOUTH_BRANCH_END_Z)),
        ((SOUTH_TURN_END_X, SOUTH_BRANCH_X[0]), SOUTH_TURN_Z),
    ):
        obj.floor("floor", x_range, z_range, 0, FLOOR_UV)

    north, south, east, west = (0, 0, 1), (0, 0, -1), (-1, 0, 0), (1, 0, 0)
    z = HALL_Z[0]
    hallway_wall(obj, north, (HALL_X[0], z), (DOORWAY_X[0], z), doors=[(-7.5, z)])
    hallway_wall(obj, north, (DOORWAY_X[0], z), (DOORWAY_X[1], z), bottom=DOOR_HEIGHT)
    hallway_wall(obj, north, (DOORWAY_X[1], z), (NORTH_BRANCH_X[0], z), doors=[(6.2, z)])
    hallway_wall(obj, north, (NORTH_BRANCH_X[1], z), (HALL_X[1], z))
    z = HALL_Z[1]
    hallway_wall(obj, south, (HALL_X[0], z), (SOUTH_BRANCH_X[0], z), doors=[(-6.3, z)])
    hallway_wall(obj, south, (SOUTH_BRANCH_X[1], z), (HALL_X[1], z), doors=[(2.6, z)])
    hallway_wall(obj, west, (HALL_X[0], HALL_Z[0]), (HALL_X[0], HALL_Z[1]), doors=[(HALL_X[0], 0.0)])
    hallway_wall(obj, east, (HALL_X[1], HALL_Z[0]), (HALL_X[1], HALL_Z[1]), doors=[(HALL_X[1], 0.0)])

    hallway_wall(obj, west, (NORTH_BRANCH_X[0], NORTH_BRANCH_END_Z), (NORTH_BRANCH_X[0], HALL_Z[0]), doors=[(NORTH_BRANCH_X[0], -4.2)])
    hallway_wall(obj, east, (NORTH_BRANCH_X[1], NORTH_TURN_Z[1]), (NORTH_BRANCH_X[1], HALL_Z[0]))
    hallway_wall(obj, north, (NORTH_BRANCH_X[0], NORTH_BRANCH_END_Z), (NORTH_TURN_END_X, NORTH_BRANCH_END_Z))
    hallway_wall(obj, south, (NORTH_BRANCH_X[1], NORTH_TURN_Z[1]), (NORTH_TURN_END_X, NORTH_TURN_Z[1]))
    hallway_wall(obj, east, (NORTH_TURN_END_X, NORTH_TURN_Z[0]), (NORTH_TURN_END_X, NORTH_TURN_Z[1]))

    hallway_wall(obj, east, (SOUTH_BRANCH_X[1], HALL_Z[1]), (SOUTH_BRANCH_X[1], SOUTH_BRANCH_END_Z))
    hallway_wall(obj, west, (SOUTH_BRANCH_X[0], HALL_Z[1]), (SOUTH_BRANCH_X[0], SOUTH_TURN_Z[0]))
    hallway_wall(obj, south, (SOUTH_TURN_END_X, SOUTH_BRANCH_END_Z), (SOUTH_BRANCH_X[1], SOUTH_BRANCH_END_Z), doors=[(-3.2, SOUTH_BRANCH_END_Z)])
    hallway_wall(obj, north, (SOUTH_TURN_END_X, SOUTH_TURN_Z[0]), (SOUTH_BRANCH_X[0], SOUTH_TURN_Z[0]))
    hallway_wall(obj, west, (SOUTH_TURN_END_X, SOUTH_TURN_Z[0]), (SOUTH_TURN_END_X, SOUTH_TURN_Z[1]))

    z = LAB_Z[1]
    lab_wall(obj, south, (LAB_X[0], z), (DOORWAY_X[0], z))
    lab_wall(obj, south, (DOORWAY_X[0], z), (DOORWAY_X[1], z), bottom=DOOR_HEIGHT)
    lab_wall(obj, south, (DOORWAY_X[1], z), (LAB_X[1], z))
    lab_wall(obj, north, (LAB_X[0], LAB_Z[0]), (LAB_X[1], LAB_Z[0]))
    lab_wall(obj, west, (LAB_X[0], LAB_Z[0]), (LAB_X[0], LAB_Z[1]))
    lab_wall(obj, east, (LAB_X[1], LAB_Z[0]), (LAB_X[1], LAB_Z[1]))


def build_doorway(obj):
    obj.wall("door_frame", (1, 0, 0), (DOORWAY_X[0], HALL_Z[0]), (DOORWAY_X[0], LAB_Z[1]), 0, DOOR_HEIGHT)
    obj.wall("door_frame", (-1, 0, 0), (DOORWAY_X[1], LAB_Z[1]), (DOORWAY_X[1], HALL_Z[0]), 0, DOOR_HEIGHT)
    obj.rect("door_frame", (0, DOOR_HEIGHT, (LAB_Z[1] + HALL_Z[0]) / 2), (1, 0, 0), (0, 0, 1),
             DOORWAY_X[1] - DOORWAY_X[0], HALL_Z[0] - LAB_Z[1])
    door_casing(obj, (0, 0, HALL_Z[0]), (0, 0, 1), 0.6, DOOR_HEIGHT)
    door_casing(obj, (0, 0, LAB_Z[1]), (0, 0, -1), 0.6, DOOR_HEIGHT)

    leaf_bottom = (DOORWAY_X[1] - 0.025, 0.0, LAB_Z[1] - 0.59)
    door_leaf(obj, leaf_bottom, (0, 0, -1), (1, 0, 0), width=1.14, height=DOOR_HEIGHT - 0.02)


def build_details(obj):
    north, south, east, west = (0, 0, 1), (0, 0, -1), (-1, 0, 0), (1, 0, 0)
    n, s = HALL_Z[0], HALL_Z[1]

    closed_door(obj, (-7.5, n), north)
    closed_door(obj, (6.2, n), north)
    closed_door(obj, (-6.3, s), south)
    closed_door(obj, (2.6, s), south)
    closed_door(obj, (HALL_X[1], 0.0), east)
    closed_door(obj, (HALL_X[0], 0.0), west)
    closed_door(obj, (NORTH_BRANCH_X[0], -4.2), west)
    closed_door(obj, (-3.2, SOUTH_BRANCH_END_Z), south)

    for x in (-2.3, 4.6, 11.0):
        fire_box(obj, (x, n), north)
    for x in (-1.2, 4.2, -8.2):
        fire_box(obj, (x, s), south)
    for x in (-7.5, 6.2):
        alarm_bell(obj, (x + 0.9, n), north)
    for x in (-6.3, 2.6):
        alarm_bell(obj, (x - 0.9, s), south)

    poster(obj, "poster_salmon", (-3.8, n), north)
    poster(obj, "poster_paper", (3.2, n), north)
    poster(obj, "poster_paper", (-9.0, s), south)
    poster(obj, "poster_salmon", (0.5, s), south)
    poster(obj, "poster_salmon", (8.7, NORTH_BRANCH_END_Z), north)
    poster(obj, "poster_paper", (-5.6, SOUTH_BRANCH_END_Z), south)

    for center_x in (-3.0, 0.0, 3.0):
        window_with_blind(obj, (center_x, LAB_Z[0]), north, 2.0)


def desk_row(obj, x_start, x_end, desk_z):
    half_depth = DESK_DEPTH / 2
    top = DESK_HEIGHT
    obj.box("desk_wood", (x_start, top - 0.03, desk_z - half_depth), (x_end, top, desk_z + half_depth))
    leg_count = int(round((x_end - x_start) / SEAT_WIDTH)) + 1
    for i in range(leg_count):
        x = x_start + i * (x_end - x_start) / (leg_count - 1)
        x = min(max(x, x_start + 0.03), x_end - 0.03)
        for z in (desk_z - half_depth + 0.04, desk_z + half_depth - 0.04):
            obj.box("frame_grey", (x - 0.02, 0.0, z - 0.02), (x + 0.02, top - 0.03, z + 0.02))
        obj.box("frame_grey", (x - 0.015, top - 0.07, desk_z - half_depth + 0.04), (x + 0.015, top - 0.03, desk_z + half_depth - 0.04))
        obj.box("frame_grey", (x - 0.015, 0.1, desk_z - half_depth + 0.04), (x + 0.015, 0.13, desk_z + half_depth - 0.04))
    for z in (desk_z - half_depth + 0.04, desk_z + half_depth - 0.04):
        obj.box("frame_grey", (x_start + 0.03, top - 0.07, z - 0.012), (x_end - 0.03, top - 0.03, z + 0.012))
    obj.box("frame_grey", (x_start + 0.03, 0.12, desk_z + half_depth - 0.052), (x_end - 0.03, 0.16, desk_z + half_depth - 0.028))


def monitor(obj, x, desk_z):
    top = DESK_HEIGHT
    screen_z = desk_z + 0.17
    obj.box("plastic_black", (x - 0.12, top, screen_z - 0.07), (x + 0.12, top + 0.015, screen_z + 0.09))
    obj.box("plastic_black", (x - 0.03, top + 0.015, screen_z + 0.03), (x + 0.03, top + 0.16, screen_z + 0.05))
    obj.box("plastic_black", (x - 0.215, top + 0.1, screen_z - 0.025), (x + 0.215, top + 0.45, screen_z + 0.025), front_material="monitor_screen", facing=(0, 0, -1))
    obj.box("plastic_black", (x - 0.15, top + 0.16, screen_z + 0.025), (x + 0.15, top + 0.39, screen_z + 0.06))


def keyboard_and_mouse(obj, x, desk_z):
    top = DESK_HEIGHT
    z = desk_z - 0.13
    obj.box("plastic_black", (x - 0.22, top, z - 0.075), (x + 0.22, top + 0.02, z + 0.075))
    obj.rect("keyboard", (x, top + 0.0205, z), (-1, 0, 0), (0, 0, 1), 0.43, 0.14)
    obj.box("plastic_black", (x + 0.3, top, z - 0.05), (x + 0.36, top + 0.03, z + 0.05))


def pc_tower(obj, x, desk_z):
    obj.box("pc_case", (x - 0.095, 0.0, desk_z - 0.2), (x + 0.095, 0.42, desk_z + 0.25), front_material="pc_front", facing=(0, 0, -1))


def bent_tube(obj, points, radius=0.011):
    for a, b in zip(points, points[1:]):
        obj.cylinder("chair_frame", a, b, radius, segments=8)


def school_chair(obj, base):
    bx, by, bz = base
    seat_y = by + 0.45
    for side in (-1, 1):
        x = bx + side * 0.19
        bent_tube(obj, [(x, by, bz + 0.23), (x, seat_y - 0.02, bz + 0.17)])
        bent_tube(obj, [(x, by, bz - 0.27), (x, seat_y - 0.02, bz - 0.19), (x, by + 0.9, bz - 0.27)])
        bent_tube(obj, [(x, seat_y - 0.025, bz + 0.17), (x, seat_y - 0.025, bz - 0.19)], 0.009)
        obj.cylinder("plastic_black", (x, by + 0.012, bz + 0.23), (x, by, bz + 0.23), 0.014, segments=8)
        obj.cylinder("plastic_black", (x, by + 0.012, bz - 0.27), (x, by, bz - 0.27), 0.014, segments=8)
    bent_tube(obj, [(bx - 0.19, seat_y - 0.03, bz + 0.15), (bx + 0.19, seat_y - 0.03, bz + 0.15)], 0.009)
    bent_tube(obj, [(bx - 0.19, by + 0.18, bz - 0.24), (bx + 0.19, by + 0.18, bz - 0.24)], 0.009)
    obj.oriented_box("chair_wood", (bx, seat_y, bz - 0.005), (1, 0, 0), (0, 0.996, 0.09), (0.42, 0.012, 0.41))
    obj.oriented_box("chair_wood", (bx, seat_y - 0.012, bz + 0.21), (1, 0, 0), (0, 0.6, 0.8), (0.42, 0.04, 0.012))
    panels = 5
    for i in range(panels):
        angle = (i - (panels - 1) / 2) * 0.16
        width = 0.43 / panels
        offset_x = math.sin(angle) * 0.6
        bulge = (1 - math.cos(angle)) * 0.6
        center = (bx + offset_x, by + 0.79, bz - 0.255 + bulge)
        right = (math.cos(angle), 0.0, math.sin(angle))
        up = (0.0, 0.985, -0.17)
        obj.oriented_box("chair_wood", center, right, up, (width + 0.003, 0.2, 0.012))


def seat_centers():
    for desk_z in DESK_ROWS_Z:
        for side in (-1, 1):
            for i in range(SEATS_PER_SIDE):
                yield side * (AISLE_HALF_WIDTH + (i + 0.5) * SEAT_WIDTH), desk_z


def build_lab_furniture():
    obj = ObjWriter(OUT, "lab_furniture", MATERIALS)
    row_length = SEATS_PER_SIDE * SEAT_WIDTH
    for desk_z in DESK_ROWS_Z:
        desk_row(obj, AISLE_HALF_WIDTH, AISLE_HALF_WIDTH + row_length, desk_z)
        desk_row(obj, -AISLE_HALF_WIDTH - row_length, -AISLE_HALF_WIDTH, desk_z)
    for x, desk_z in seat_centers():
        if (x, desk_z) != FREE_MONITOR_SEAT:
            monitor(obj, x, desk_z)
        keyboard_and_mouse(obj, x, desk_z)
        pc_tower(obj, x + 0.33, desk_z)
        if (x, desk_z) != INTERACTIVE_CHAIR_SEAT:
            school_chair(obj, (x, 0.0, desk_z - CHAIR_BEHIND_DESK))
    obj.save()


def build_lab_chair():
    obj = ObjWriter(OUT, "lab_chair", MATERIALS)
    school_chair(obj, (0.0, 0.0, 0.0))
    obj.save()


def build_whiteboard():
    obj = ObjWriter(OUT, "whiteboard", MATERIALS)
    half_w, half_h, depth = 1.2, 0.6, 0.025
    obj.box("alu_frame", (-half_w, -half_h, -depth), (half_w, half_h, 0.0), front_material="whiteboard", facing=(0, 0, -1))
    rail = 0.025
    for y in (-half_h, half_h):
        obj.box("alu_frame", (-half_w - rail, y - rail, -depth - 0.012), (half_w + rail, y + rail, 0.0))
    for x in (-half_w, half_w):
        obj.box("alu_frame", (x - rail, -half_h - rail, -depth - 0.012), (x + rail, half_h + rail, 0.0))
    tray_y = -half_h - 0.03
    obj.box("alu_frame", (-0.8, tray_y - 0.015, -0.1), (0.8, tray_y, 0.0))
    obj.box("alu_frame", (-0.8, tray_y, -0.105), (0.8, tray_y + 0.02, -0.095))
    for x, material in ((-0.5, "marker_blue"), (-0.38, "fire_red"), (-0.26, "plastic_black")):
        obj.cylinder(material, (x, tray_y + 0.012, -0.05), (x + 0.12, tray_y + 0.012, -0.05), 0.009, segments=10)
    obj.box("plastic_black", (0.3, tray_y, -0.08), (0.45, tray_y + 0.035, -0.03))
    obj.box("chair_frame", (0.3, tray_y + 0.035, -0.08), (0.45, tray_y + 0.045, -0.03))
    obj.save()


def build_exam_papers():
    obj = ObjWriter(OUT, "exam_papers", MATERIALS)
    sheet = 0.0016
    sheets = 34
    for i in range(sheets):
        angle = math.sin(i * 1.7) * 0.06
        shift = (math.sin(i * 2.3) * 0.006, math.cos(i * 1.1) * 0.006)
        right = (math.cos(angle), 0.0, -math.sin(angle))
        flat_up = (-math.sin(angle), 0.0, -math.cos(angle))
        center = (shift[0], sheet * (i + 0.5), shift[1])
        front = "exam_paper" if i == sheets - 1 else "paper_stack"
        obj.oriented_box("paper_stack", center, right, flat_up, (0.21, 0.297, sheet), front_material=front)
    obj.box("steel", (-0.004, sheets * sheet, 0.11), (0.004, sheets * sheet + 0.004, 0.14))
    obj.save()


def build_bookshelf():
    obj = ObjWriter(OUT, "bookshelf", MATERIALS)
    width, height, depth, board = 0.9, 1.9, 0.33, 0.022
    half_w = width / 2
    obj.box("shelf_wood", (-half_w, 0.0, 0.0), (half_w, height, 0.01))
    for x in (-half_w, half_w - board):
        obj.box("shelf_wood", (x, 0.0, 0.0), (x + board, height, depth))
    obj.box("shelf_wood", (-half_w, height - board, 0.0), (half_w, height, depth))
    obj.box("shelf_wood", (-half_w + board, 0.0, 0.0), (half_w - board, 0.08, depth))
    shelf_heights = (0.08, 0.5, 0.9, 1.3)
    for y in shelf_heights[1:]:
        obj.box("shelf_wood", (-half_w + board, y - board, 0.0), (half_w - board, y, depth - 0.01))
    for row, y in enumerate(shelf_heights):
        x = -half_w + board + 0.01
        group = 0
        while x < half_w - board - 0.08:
            group_width = 0.14 + ((row * 3 + group) * 0.05) % 0.16
            group_width = min(group_width, half_w - board - 0.01 - x)
            book_height = 0.26 + ((row + group * 2) % 4) * 0.025
            material = "book_spines" if (row + group) % 2 == 0 else "book_spines_dark"
            obj.box("paper_stack", (x, y, 0.04), (x + group_width, y + book_height, depth - 0.03), front_material=material)
            x += group_width + 0.01 + (0.05 if (row + group) % 3 == 2 else 0.0)
            group += 1
    obj.save()


def build_room():
    obj = ObjWriter(OUT, "room", MATERIALS)
    build_floor_and_walls(obj)
    build_doorway(obj)
    build_details(obj)
    obj.save()


def ceiling_lights_along(obj, start, end, fixed, along_x):
    position = start
    while position <= end + 1e-6:
        x_range = (position - 0.3, position + 0.3) if along_x else (fixed - 0.3, fixed + 0.3)
        z_range = (fixed - 0.3, fixed + 0.3) if along_x else (position - 0.3, position + 0.3)
        obj.ceiling("light_panel", x_range, z_range, CEILING_HEIGHT - 0.005)
        position += 2.4


def tube_fixture(obj, x, z):
    obj.box("fixture_white", (x - 0.62, CEILING_HEIGHT - 0.09, z - 0.12), (x + 0.62, CEILING_HEIGHT, z + 0.12))
    obj.ceiling("tube_diffuser", (x - 0.58, x + 0.58), (z - 0.09, z + 0.09), CEILING_HEIGHT - 0.092)


def cctv_dome(obj, x, z):
    obj.cylinder("fixture_white", (x, CEILING_HEIGHT, z), (x, CEILING_HEIGHT - 0.03, z), 0.08, segments=20)
    profile = [(0.07, 0.0), (0.068, -0.02), (0.058, -0.055), (0.035, -0.08), (0.0, -0.09)]
    obj.lathe("cctv_dome", (x, CEILING_HEIGHT - 0.03, z), profile, segments=20, cap_bottom=False)


def smoke_detector(obj, x, z):
    obj.cylinder("fixture_white", (x, CEILING_HEIGHT, z), (x, CEILING_HEIGHT - 0.045, z), 0.06, segments=16)


def build_ceiling():
    obj = ObjWriter(OUT, "ceiling", MATERIALS)
    for x_range, z_range in (
        (HALL_X, HALL_Z),
        (NORTH_BRANCH_X, (NORTH_BRANCH_END_Z, HALL_Z[0])),
        ((NORTH_BRANCH_X[1], NORTH_TURN_END_X), NORTH_TURN_Z),
        (SOUTH_BRANCH_X, (HALL_Z[1], SOUTH_BRANCH_END_Z)),
        ((SOUTH_TURN_END_X, SOUTH_BRANCH_X[0]), SOUTH_TURN_Z),
    ):
        obj.ceiling("ceiling_tile", x_range, z_range, CEILING_HEIGHT, CEILING_TILE_UV)
    obj.ceiling("lab_ceiling", LAB_X, LAB_Z, CEILING_HEIGHT, (2.0, 2.0))

    ceiling_lights_along(obj, -9.0, 11.0, 0.0, True)
    ceiling_lights_along(obj, -4.7, -2.3, 8.7, False)
    ceiling_lights_along(obj, 10.5, 14.0, -4.3, True)
    ceiling_lights_along(obj, 2.3, 4.7, -3.2, False)
    ceiling_lights_along(obj, -8.0, -5.6, 4.3, True)

    for row_x in (-2.5, 2.5):
        for z in (-2.9, -4.9, -6.9, -8.6):
            tube_fixture(obj, row_x, z)

    cctv_dome(obj, 5.4, 0.85)
    cctv_dome(obj, -4.8, -8.8)
    for x in (-6.0, 1.8, 9.0):
        smoke_detector(obj, x, -0.7)
    smoke_detector(obj, 0.0, -5.4)

    sign_x = HALL_X[1] - 1.2
    obj.box("exit_sign", (sign_x - 0.03, 2.48, -0.22), (sign_x + 0.03, 2.68, 0.22), front_material="exit_sign", facing=(-1, 0, 0))
    for z in (-0.15, 0.15):
        obj.cylinder("steel", (sign_x, 2.68, z), (sign_x, CEILING_HEIGHT, z), 0.004, segments=6, caps=False)
    obj.save()


if __name__ == "__main__":
    make_textures()
    build_room()
    build_ceiling()
    build_lab_furniture()
    build_lab_chair()
    build_whiteboard()
    build_exam_papers()
    build_bookshelf()
    print("Scene 1 written to", OUT)
