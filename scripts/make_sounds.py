#!/usr/bin/env python3
"""يولّد الأصوات الخاصة باللعبة رياضيًا: اليد المطاطية، الكهرباء، الإنذار، تشويش السماعة وغيرها."""
import math, os, random, struct, sys, wave

RATE = 44100
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "assets", "audio")
rnd = random.Random(7)


def save(name, x, peak=0.85):
    m = max(1e-9, max(abs(v) for v in x))
    path = os.path.join(ROOT, name + ".wav")
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with wave.open(path, "wb") as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(RATE)
        w.writeframes(b"".join(struct.pack("<h", int(max(-1, min(1, v / m * peak)) * 32767)) for v in x))


def n(sec): return int(sec * RATE)
def noise(k): return [rnd.uniform(-1, 1) for _ in range(k)]


def band(x, f, q):
    """مرشح تمرير نطاق؛ f رقم أو دالة في الزمن"""
    lo = bd = 0.0
    out = []
    for i, v in enumerate(x):
        c = 2 * math.sin(math.pi * min(0.24, (f(i / RATE) if callable(f) else f) / RATE))
        lo += c * bd
        hi = v - lo - bd / q
        bd += c * hi
        out.append(bd)
    return out


def low(x, f):
    a, y, out = 1 - math.exp(-2 * math.pi * f / RATE), 0.0, []
    for v in x:
        y += a * (v - y)
        out.append(y)
    return out


def env(x, a, d, power=1.0):
    k = len(x)
    return [v * min(1, i / RATE / a) * math.exp(-i / RATE / d) * min(1, (k - i) / (0.004 * RATE)) ** power for i, v in enumerate(x)]


def mix(*parts):
    out = [0.0] * max(int(at * RATE) + len(p) for at, g, p in parts)
    for at, g, p in parts:
        o = int(at * RATE)
        for i, v in enumerate(p): out[o + i] += g * v
    return out


def loop(x, fade=0.25):
    """يدمج النهاية في البداية حتى لا يُسمع القطع"""
    k = n(fade)
    body = x[:-k]
    for i in range(k):
        t = i / k
        body[i] = body[i] * math.sqrt(t) + x[len(x) - k + i] * math.sqrt(1 - t)
    return body


def tone(sec, f, shape=math.sin):
    ph, out = 0.0, []
    for i in range(n(sec)):
        ph += (f(i / RATE) if callable(f) else f) / RATE
        out.append(shape(2 * math.pi * ph))
    return out


def saw(p): return 2 * ((p / (2 * math.pi)) % 1) - 1


def ring(sec, freqs, decay):
    out = [0.0] * n(sec)
    for f, g in freqs:
        for i, v in enumerate(tone(sec, f)): out[i] += v * g * math.exp(-i / RATE / (decay * (900 / f) ** 0.4))
    return out


def hands():
    x = band(noise(n(0.42)), lambda t: 350 + 2600 * t, 2.2)
    y = tone(0.42, lambda t: 90 + 520 * t * t * 4)
    save("sfx/hand_shoot", [(a * 0.7 + b * 0.35) * math.sin(math.pi * min(1, i / len(x))) ** 0.6 * (1 - i / len(x)) for i, (a, b) in enumerate(zip(x, y))])
    x = band(noise(n(1.6)), lambda t: 420 + 160 * math.sin(t * 17) + 90 * math.sin(t * 43), 6)
    y = tone(1.6, lambda t: 74 + 9 * math.sin(t * 11))
    save("sfx/hand_loop", loop([a * 0.8 + b * 0.25 for a, b in zip(x, y)]), 0.6)
    for k in range(3):
        f = rnd.uniform(170, 240)
        save(f"sfx/hand_hit_{k + 1}", mix((0, 1, env(low(noise(n(0.12)), 1500), 0.0008, 0.02)), (0, 0.9, env(tone(0.16, lambda t: f * (1 - 2.2 * t)), 0.001, 0.035)), (0.02, 0.35, env(band(noise(n(0.1)), 900, 4), 0.004, 0.02))))
    save("sfx/hand_back", mix((0, 0.7, [v * (i / n(0.22)) ** 2 for i, v in enumerate(band(noise(n(0.22)), lambda t: 2400 - 6000 * t, 3))]), (0.21, 1, env(low(noise(n(0.1)), 1100), 0.0008, 0.018)), (0.21, 0.8, env(tone(0.12, lambda t: 210 - 700 * t), 0.001, 0.03))))


def electric():
    def crackle(sec, rate, tail=0.004):
        x = [0.0] * n(sec)
        i = 0
        while True:
            i += int(rnd.expovariate(rate) * RATE) + 1
            if i >= len(x): return x
            g = rnd.uniform(0.2, 1) ** 2
            for j in range(min(len(x) - i, int(tail * 5 * RATE))): x[i + j] += g * rnd.uniform(-1, 1) * math.exp(-j / RATE / tail)
    hum = tone(2.2, 100, saw)
    save("sfx/buzz_loop", loop([a * 0.35 * (0.8 + 0.2 * math.sin(i / RATE * 31)) + b for i, (a, b) in enumerate(zip(band(hum, 900, 1.2), crackle(2.2, 55, 0.002)))]), 0.6)
    save("sfx/hum_loop", loop([a + b * 0.5 + c * 0.14 for a, b, c in zip(tone(2.5, 100), tone(2.5, 200), band(noise(n(2.5)), 3000, 3))]), 0.5)
    for k in range(3):
        sec = 0.55
        x = [a * 0.8 + b for a, b in zip(band(tone(sec, 60 + k * 13, saw), 1800, 1.1), crackle(sec, 260, 0.003))]
        save(f"sfx/zap_{k + 1}", env(x, 0.002, 0.16))
    x = band(tone(1.1, lambda t: 40 + 160 * min(1, t * 1.6), saw), lambda t: 500 + 2400 * min(1, t * 1.4), 2)
    save("sfx/sword_on", mix((0, 1, [v * min(1, i / RATE * 3) * math.exp(-max(0, i / RATE - 0.5) * 3) for i, v in enumerate(x)]), (0, 0.6, env(crackle(1.0, 120), 0.01, 0.4))))
    for k in range(3):
        sec = 0.3
        x = band(noise(n(sec)), lambda t, k=k: 600 + 2600 * math.sin(math.pi * t / 0.3) + k * 180, 2.5)
        z = band(tone(sec, 110 + k * 12, saw), 1500, 1.5)
        save(f"sfx/sword_swing_{k + 1}", [(a + b * 0.5) * math.sin(math.pi * i / len(x)) ** 1.4 for i, (a, b) in enumerate(zip(x, z))])
    charge = [a * (0.2 + 0.8 * i / n(1.2)) for i, a in enumerate(band(tone(1.2, lambda t: 80 + 300 * t * t, saw), lambda t: 600 + 2000 * t, 2))]
    save("sfx/charge", mix((0, 1, charge), (0, 0.5, crackle(1.2, 70)), (1.2, 1.2, env(crackle(0.4, 300), 0.001, 0.1))))


def radio():
    def hiss(sec): return [a * 0.6 + b * 0.8 for a, b in zip(band(noise(n(sec)), 1900, 0.9), band(noise(n(sec)), lambda t: 900 + 700 * math.sin(t * 37), 5))]
    x = hiss(0.38)
    save("sfx/radio_in", mix((0, 0.9, env(low(noise(n(0.03)), 2500), 0.0005, 0.006)), (0.02, 1, [v * min(1, (len(x) - i) / n(0.2)) for i, v in enumerate(x)])))
    x = hiss(0.3)
    save("sfx/radio_out", mix((0, 0.8, [v * min(1, i / n(0.1)) for i, v in enumerate(x)]), (0.29, 1.1, env(low(noise(n(0.04)), 2200), 0.0005, 0.008))))
    save("sfx/radio_loop", loop([v * (0.7 + 0.3 * math.sin(i / RATE * 9) * math.sin(i / RATE * 2.3)) for i, v in enumerate(hiss(2.4))]), 0.5)


def feedback():
    save("sfx/correct", mix((0, 0.8, env(ring(0.9, [(587, 1), (1174, 0.3)], 0.35), 0.004, 0.3)), (0.13, 1, env(ring(1.1, [(880, 1), (1760, 0.3), (2640, 0.1)], 0.4), 0.004, 0.4))))
    save("sfx/wrong", mix((0, 1, env(low(tone(0.5, 98, saw), 900), 0.004, 0.2)), (0, 0.9, env(low(tone(0.5, 104, saw), 900), 0.004, 0.2))))
    save("sfx/done", mix(*[(k * 0.11, 0.8, env(ring(1.6, [(f, 1), (f * 2, 0.35), (f * 3, 0.1)], 0.6), 0.005, 0.6)) for k, f in enumerate((392, 494, 587, 784))]))
    save("sfx/pickup_big", mix((0, 0.6, env(tone(1.4, lambda t: 220 + 60 * t), 0.2, 0.6)), (0.1, 0.8, env(ring(1.6, [(659, 1), (988, 0.6), (1318, 0.3)], 0.6), 0.01, 0.6))))


def world():
    siren = [math.tanh(2.2 * v) for v in tone(2.0, lambda t: 420 + 230 * (0.5 - 0.5 * math.cos(math.pi * t)))]
    save("sfx/alarm_loop", low(siren, 2600), 0.6)
    save("sfx/steam_loop", loop(band(noise(n(2.0)), lambda t: 3400 + 500 * math.sin(t * 13), 0.9)), 0.45)


def music():
    sec = 16.0
    parts = [tone(sec, f) for f in (43.65, 43.95, 65.4, 87.6)]
    air = band(noise(n(sec)), lambda t: 260 + 90 * math.sin(t * 0.8), 4)
    save("sfx/drone_loop", loop([a + b + c * 0.5 * (0.6 + 0.4 * math.sin(i / RATE * 0.8)) + d * 0.22 * (0.5 + 0.5 * math.sin(i / RATE * 0.39)) + e * 0.6 for i, (a, b, c, d, e) in enumerate(zip(*parts, air))], 2.0), 0.7)
    # المطاردة: طبل متسارع وأوتار متنافرة
    bar = 60 / 148
    out = [0.0] * n(bar * 16)
    def put(at, x, g):
        o = n(at)
        for i, v in enumerate(x): out[(o + i) % len(out)] += v * g
    kick = env(tone(0.3, lambda t: 58 + 90 * math.exp(-t * 40)), 0.002, 0.09)
    tom = env(mix((0, 1, tone(0.25, lambda t: 110 - 90 * t)), (0, 0.4, low(noise(n(0.25)), 900))), 0.002, 0.06)
    for b in range(16):
        put(b * bar, kick, 1)
        put((b + 0.5) * bar, tom, 0.5 if b % 2 else 0.3)
        if b % 4 == 3: put((b + 0.75) * bar, tom, 0.6)
    k = len(out)
    strings = [0.0] * k
    for f, g in ((220 * 2 ** (1 / 12), 0.5), (220, 0.5), (311, 0.35), (329.6, 0.25), (55, 0.9)):
        f = round(f * k / RATE) * RATE / k
        for i in range(k): strings[i] += g * saw(2 * math.pi * f * i / RATE) * (0.55 + 0.45 * abs(math.sin(math.pi * i / RATE / bar * 2)))
    strings = low(strings, 1500)
    save("sfx/chase_loop", [a + 0.42 * b for a, b in zip(out, strings)], 0.75)
    x = [a * 0.5 + b * 0.5 + c for a, b, c in zip(tone(1.8, lambda t: 740 + 40 * math.sin(t * 50), saw), tone(1.8, lambda t: 1108 - 50 * t, saw), band(noise(n(1.8)), 2400, 1.2))]
    save("sfx/stinger", mix((0, 0.9, env(low(x, 5000), 0.003, 0.45)), (0, 1.3, env(tone(1.4, lambda t: 70 - 20 * t), 0.002, 0.4))))


def phone():
    global rnd
    keep, rnd = rnd, random.Random(52)
    save("sfx/phone_dead", mix((0, 0.8, env(ring(0.3, [(620, 1), (1240, 0.2)], 0.12), 0.003, 0.08)), (0.16, 0.9, env(ring(0.4, [(415, 1), (830, 0.2)], 0.12), 0.003, 0.10))), 0.5)
    rnd = keep


# بلا اسم يولّد كل شيء؛ ومع أسماء يولّد المجموعات المطلوبة وحدها
groups = [hands, electric, radio, feedback, world, music, phone]
for g in groups:
    if len(sys.argv) < 2 or g.__name__ in sys.argv[1:]: g()
print("تم توليد الأصوات في", os.path.normpath(ROOT))
