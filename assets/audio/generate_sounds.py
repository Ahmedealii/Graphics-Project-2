import math
import os
import random
import struct
import wave

OUT = os.path.dirname(os.path.abspath(__file__))
RATE = 22050


def write_wav(name, samples):
    peak = max(1e-6, max(abs(s) for s in samples))
    gain = min(1.0, 0.9 / peak)
    with wave.open(os.path.join(OUT, name), "w") as file:
        file.setnchannels(1)
        file.setsampwidth(2)
        file.setframerate(RATE)
        file.writeframes(b"".join(struct.pack("<h", int(max(-1.0, min(1.0, s * gain)) * 32767)) for s in samples))
    print("wrote", name, round(len(samples) / RATE, 2), "s")


def note(semitones_from_a4):
    return 440.0 * 2 ** (semitones_from_a4 / 12)


def background_music():
    chords = [(-12, -9, -5), (-16, -12, -9), (-21, -17, -14), (-14, -10, -7)]
    chord_seconds = 4.0
    total = int(RATE * chord_seconds * len(chords) * 2)
    samples = [0.0] * total
    for repeat in range(2):
        for index, chord in enumerate(chords):
            start = int((repeat * len(chords) + index) * chord_seconds * RATE)
            length = int(chord_seconds * RATE)
            for semitone in chord + (chord[0] - 12,):
                frequency = note(semitone)
                step = 2 * math.pi * frequency / RATE
                for i in range(length):
                    t = i / length
                    envelope = min(1.0, t / 0.25) * min(1.0, (1.0 - t) / 0.25)
                    samples[start + i] += 0.12 * envelope * (math.sin(step * i) + 0.25 * math.sin(2 * step * i))
            arpeggio = [chord[0] + 12, chord[1] + 12, chord[2] + 12, chord[1] + 12] * 2
            for beat, semitone in enumerate(arpeggio):
                pluck_start = start + int(beat * 0.5 * RATE)
                frequency = note(semitone)
                step = 2 * math.pi * frequency / RATE
                for i in range(int(0.5 * RATE)):
                    decay = math.exp(-i / (0.12 * RATE))
                    samples[pluck_start + i] += 0.07 * decay * math.sin(step * i)
    return samples


def interaction():
    length = int(0.6 * RATE)
    samples = []
    for i in range(length):
        t = i / RATE
        first = math.exp(-t * 7) * math.sin(2 * math.pi * 880 * t)
        second = math.exp(-max(0.0, t - 0.09) * 6) * math.sin(2 * math.pi * 1318.5 * t) if t > 0.09 else 0.0
        samples.append(0.5 * first + 0.5 * second)
    return samples


def scene_switch():
    rng = random.Random(7)
    length = int(0.7 * RATE)
    samples = []
    low = 0.0
    phase = 0.0
    for i in range(length):
        t = i / length
        cutoff = 0.02 + 0.3 * math.sin(math.pi * t)
        low += cutoff * (rng.uniform(-1, 1) - low)
        phase += 2 * math.pi * (220 + 440 * t) / RATE
        envelope = math.sin(math.pi * t)
        samples.append(envelope * (0.8 * low + 0.25 * math.sin(phase)))
    return samples


def horror_toggle():
    rng = random.Random(13)
    length = int(1.8 * RATE)
    samples = []
    low = 0.0
    for i in range(length):
        t = i / RATE
        boom = math.exp(-t * 3) * math.sin(2 * math.pi * (55 - 15 * t) * t)
        tremolo = 0.6 + 0.4 * math.sin(2 * math.pi * 7 * t)
        cluster = sum(math.sin(2 * math.pi * f * t) for f in (311.1, 329.6, 440.0 * 2 ** (6 / 12))) / 3
        swell = min(1.0, t / 0.4) * math.exp(-max(0.0, t - 0.6) * 2.5)
        low += 0.05 * (rng.uniform(-1, 1) - low)
        samples.append(0.9 * boom + 0.35 * swell * tremolo * cluster + 0.4 * swell * low)
    return samples


if __name__ == "__main__":
    write_wav("background_music.wav", background_music())
    write_wav("interaction.wav", interaction())
    write_wav("scene_switch.wav", scene_switch())
    write_wav("horror_toggle.wav", horror_toggle())
