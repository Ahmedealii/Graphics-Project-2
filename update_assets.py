import math
import os
import random
import struct
import sys
import wave

sys.path.insert(0, os.path.abspath("assets/models"))
from gen_common import ObjWriter

p_dir = "assets/models/player"
os.makedirs(p_dir, exist_ok=True)

p_mats = {
    "k_shoes": "k_shoes.png",
    "k_jeans": "k_jeans.png",
    "k_hoodie": "k_hoodie.png",
    "k_backpack": "k_backpack.png",
    "k_skin": "k_skin.png",
    "k_hair": "k_hair.png",
    "k_face": "k_face.png",
}

torso = ObjWriter(p_dir, "student_torso", p_mats)
torso.box("k_hoodie", (-0.11, 0.85, -0.18), (0.11, 1.42, 0.18))
torso.box("k_backpack", (-0.25, 0.92, -0.15), (-0.11, 1.38, 0.15))
torso.box("k_skin", (-0.04, 1.42, -0.04), (0.04, 1.48, 0.04))
torso.box("k_hair", (-0.10, 1.48, -0.10), (0.10, 1.70, 0.10), front_material="k_face", facing=(1, 0, 0))
torso.save()

l_leg = ObjWriter(p_dir, "student_left_leg", p_mats)
l_leg.box("k_jeans", (-0.07, -0.77, -0.045), (0.07, 0.0, 0.045))
l_leg.box("k_shoes", (-0.08, -0.85, -0.055), (0.12, -0.77, 0.045))
l_leg.save()

r_leg = ObjWriter(p_dir, "student_right_leg", p_mats)
r_leg.box("k_jeans", (-0.07, -0.77, -0.045), (0.07, 0.0, 0.045))
r_leg.box("k_shoes", (-0.08, -0.85, -0.045), (0.12, -0.77, 0.055))
r_leg.save()

l_arm = ObjWriter(p_dir, "student_left_arm", p_mats)
l_arm.box("k_hoodie", (-0.06, -0.50, -0.04), (0.06, 0.0, 0.04))
l_arm.box("k_skin", (-0.05, -0.60, -0.03), (0.05, -0.50, 0.03))
l_arm.save()

r_arm = ObjWriter(p_dir, "student_right_arm", p_mats)
r_arm.box("k_hoodie", (-0.06, -0.50, -0.04), (0.06, 0.0, 0.04))
r_arm.box("k_skin", (-0.05, -0.60, -0.03), (0.05, -0.50, 0.03))
r_arm.save()

os.makedirs("assets/audio", exist_ok=True)
sr = 22050
random.seed(42)

with wave.open("assets/audio/footsteps.wav", "w") as wf:
    wf.setnchannels(1)
    wf.setsampwidth(2)
    wf.setframerate(sr)
    dur = 0.22
    lp = 0.0
    frames = []
    for i in range(int(sr * dur)):
        t = i / sr
        noise = random.uniform(-1.0, 1.0)
        lp = lp * 0.72 + noise * 0.28
        heel = math.exp(-t * 55.0) * (0.55 * lp + 0.45 * math.sin(2 * math.pi * (95.0 - 40.0 * min(t * 20, 1.0)) * t))
        toe_t = max(0.0, t - 0.075)
        toe = (math.exp(-toe_t * 65.0) if t >= 0.075 else 0.0) * (0.65 * lp + 0.35 * math.sin(2 * math.pi * 120.0 * toe_t))
        val = 0.85 * heel + 0.60 * toe
        frames.append(struct.pack("<h", int(max(-1.0, min(1.0, val)) * 28000)))
    wf.writeframes(b"".join(frames))

with wave.open("assets/audio/boundary_bump.wav", "w") as wf:
    wf.setnchannels(1)
    wf.setsampwidth(2)
    wf.setframerate(sr)
    dur = 0.24
    lp = 0.0
    frames = []
    for i in range(int(sr * dur)):
        t = i / sr
        noise = random.uniform(-1.0, 1.0)
        lp = lp * 0.88 + noise * 0.12
        freq = 115.0 * math.exp(-t * 14.0) + 42.0
        thud = math.exp(-t * 19.0) * math.sin(2 * math.pi * freq * t)
        impact = math.exp(-t * 48.0) * lp * 0.7
        val = 0.85 * thud + 0.45 * impact
        frames.append(struct.pack("<h", int(max(-1.0, min(1.0, val)) * 30000)))
    wf.writeframes(b"".join(frames))

with wave.open("assets/audio/horror_ambience.wav", "w") as wf:
    wf.setnchannels(1)
    wf.setsampwidth(2)
    wf.setframerate(sr)
    dur = 5.0
    lp = 0.0
    frames = []
    for i in range(int(sr * dur)):
        t = i / sr
        fade = min(1.0, t / 0.35) * min(1.0, (dur - t) / 0.6)
        drone = 0.40 * math.sin(2 * math.pi * 46.0 * t) + 0.35 * math.sin(2 * math.pi * 48.8 * t) + 0.30 * math.sin(2 * math.pi * 65.4 * t)
        tremolo = 0.65 + 0.35 * math.sin(2 * math.pi * 2.7 * t)
        screech_env = math.exp(-((t - 1.6) ** 2) / 0.18) + 0.9 * math.exp(-((t - 3.6) ** 2) / 0.22)
        screech = screech_env * 0.35 * math.sin(2 * math.pi * (415.0 + 18.0 * math.sin(2 * math.pi * 5.0 * t)) * t)
        lp = lp * 0.85 + random.uniform(-1.0, 1.0) * 0.15
        wind = lp * (0.20 + 0.25 * (0.5 + 0.5 * math.sin(2 * math.pi * 0.7 * t)))
        val = fade * (drone * tremolo + screech + wind) * 0.65
        frames.append(struct.pack("<h", int(max(-1.0, min(1.0, val)) * 29000)))
    wf.writeframes(b"".join(frames))

print("Done!")