#!/usr/bin/env python3
"""يقص تسجيلات حقيقية (CC0 من OpenGameArt) إلى أصوات اللعبة. المصادر مذكورة في assets/CREDITS.md.
الاستعمال: real_sounds.py مجلد_التسجيلات   وكل تسجيل فيه wav أحادي 44100 باسم: الصفحة~الملف.wav"""
import array, math, os, sys, wave

RATE, RAW = 44100, sys.argv[1]
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "assets", "audio")


def read(name, a=0.0, b=1e9):
    w = wave.open(os.path.join(RAW, name + ".wav"))
    x = array.array("h", w.readframes(w.getnframes()))[int(a * RATE):int(min(b, 1e6) * RATE)]
    return [v / 32768 for v in x]
def high(x, f):
    k, y, out = 1 - math.exp(-2 * math.pi * f / RATE), 0.0, []
    for v in x: y += k * (v - y); out.append(v - y)
    return out
def low(x, f):
    k, y, out = 1 - math.exp(-2 * math.pi * f / RATE), 0.0, []
    for v in x: y += k * (v - y); out.append(y)
    return out
def pitch(x, p):
    return [x[int(i * p)] + (x[int(i * p) + 1] - x[int(i * p)]) * (i * p % 1) for i in range(int((len(x) - 2) / p))]
def fade(x, a=0.004, d=0.03):
    n = len(x)
    return [v * min(1, i / RATE / a) * min(1, (n - i) / RATE / d) for i, v in enumerate(x)]
def norm(x):
    m = max(map(abs, x)) or 1
    return [v / m for v in x]
def mix(*parts):
    out = [0.0] * max(int(at * RATE) + len(p) for at, g, p in parts)
    for at, g, p in parts:
        o = int(at * RATE)
        for i, v in enumerate(norm(p)): out[o + i] += g * v
    return out
def loop(x, sec):
    k = int(sec * RATE); body = x[:-k]
    for i in range(k): body[i] = body[i] * math.sqrt(i / k) + x[len(x) - k + i] * math.sqrt(1 - i / k)
    return body
def save(name, x):
    path = os.path.join(ROOT, name + ".wav")
    with wave.open(path, "wb") as w:
        w.setparams((1, 2, RATE, 0, "NONE", ""))
        w.writeframes(array.array("h", (int(v * 0.85 * 32767) for v in norm(x))).tobytes())
    print(name, round(len(x) / RATE, 2))


S = "scrapes~scrape-%d.wav"
F = "footsteps-leather-cloth-armor~footsteps~step_%s.ogg"
# قدم الوحش: وقع ثقيل مكتوم، ومعه احتكاك خافت لمخالب على الأرض. لا طقة حادة
soles = ["lth1", "lth2", "lth33", "lth4", "cloth2", "cloth4", "lth1", "lth4"]
for k, s in enumerate(soles):
    drag = fade(low(read(S % (3 + k % 6), 0.25 + 0.05 * k, 0.47 + 0.05 * k), 2600), 0.05, 0.12)
    save(f"monster/claw_{k + 1}", mix((0, 1, fade(low(pitch(read(F % s), 0.74 + 0.035 * k), 1800), 0.003, 0.08)), (0.05, 0.24, drag)))
for k, s in enumerate((5, 7, 8, 4)):
    save(f"monster/scrape_{k + 1}", fade(low(pitch(read(S % s), 0.8), 4200), 0.05, 0.2))
cloth = "fabric-rustling~rustling.ogg"
for k, a in enumerate((2.6, 6.75, 8.75, 12.6)):
    save(f"monster/fur_{k + 1}", fade(low(high(high(read(cloth, a, a + 0.6), 160), 160), 3500), 0.12, 0.25))
save("sfx/rain_loop", loop(high(read("rain-loopable~1.ogg", 0, 22), 45), 2.0))
def bright(a, b, rise):
    x = high(read("rain-long-thunder~rain-thunder.ogg", a, b), 28)   # نبرز وسط الهدير حتى يُسمع في سماعات الحاسوب
    return fade([u + 1.6 * v for u, v in zip(x, high(x, 190))], rise, 4.0)
save("sfx/thunder_1", bright(21.2, 33, 0.25))
save("sfx/thunder_2", bright(24.4, 35, 0.12))
base = "dripping-water-loop~atmosbasement.mp3_.flac"
drops = (1.13, 1.53, 2.24, 5.33)
for k, a in enumerate(drops): save(f"sfx/drip_{k + 1}", fade(high(read(base, a, a + 0.38), 180), 0.01, 0.15))
save("sfx/heart", fade(read("heart", 0, 0.9), 0.002, 0.01))
tired = "breathing-tired~breathing_tired.wav"
save("sfx/pant_1", fade(high(read(tired), 90), 0.06, 0.2))
save("sfx/pant_2", fade(high(pitch(read(tired), 1.07), 90), 0.06, 0.2))
A, M = "100-cc0-sfx~%s.ogg", "100-cc0-metal-and-wood-sfx~%s.ogg"
D = "door-open-door-close-set~qubodup-DoorSet~flac~qubodup-Door%s.flac"
save("sfx/slam", mix((0, 1, pitch(read(M % "metal_slam_01"), 0.62)), (0.01, 0.7, pitch(read(A % "metal_12"), 0.7)), (0.0, 0.6, pitch(read(D % "Close06"), 0.75)), (0.16, 0.3, pitch(read(A % "metal_08"), 0.7))))
buzz = fade(read(A % "machine_03", 0.02, 0.42), 0.02, 0.05)
save("sfx/phone_buzz", mix((0, 1, pitch(buzz, 1.12)), (0.5, 1, pitch(buzz, 1.12))))
C = "80-cc0-creature-sfx~cough_0%d.ogg"
save("sfx/cough_1", mix((0, 1, read(C % 1)), (0.5, 0.7, read(C % 2))))
save("sfx/cough_2", read(C % 3))
# القائمة: لمسة قماش خافتة. والكشاف: زر حقيقي بلا حدة
save("sfx/tick", fade(low(read(F % "cloth1"), 1800), 0.004, 0.08))
save("sfx/torch", fade(low(pitch(read("100-cc0-sfx-2~sfx100v2_switch_02.ogg"), 0.8), 1700), 0.003, 0.05))
