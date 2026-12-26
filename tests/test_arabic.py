#!/usr/bin/env python3
"""يقارن تشكيلنا للنص العربي بمكتبة fribidi القياسية على جمل متنوعة وعلى كل نصوص اللعبة."""
import ctypes, pathlib, re, subprocess, sys

root = pathlib.Path(__file__).resolve().parent.parent
fb = ctypes.CDLL("libfribidi.so.0")
MARKS = set(range(0x64B, 0x660)) | {0x670, 0xFEFF}

def reference(text):
    cps = [ord(c) for c in text if ord(c) not in MARKS]
    n = len(cps)
    src, dst = (ctypes.c_uint32 * (n + 1))(*cps), (ctypes.c_uint32 * (n + 1))()
    base = ctypes.c_uint32(0x111)  # FRIBIDI_PAR_RTL
    assert fb.fribidi_log2vis(src, n, ctypes.byref(base), dst, None, None, None)
    # الهمزة المفردة لها رمزان بنفس الرسم (621 وFE80)
    return [0xFE80 if c == 0x621 else c for c in dst[:n] if c != 0xFEFF]

lines = [
    "معمل الأحياء الحيوية", "العيّنة صفر", "الأستاذ عبدالرحمن", "لا إله إلا الله", "الآن والأمس والإنسان",
    "شيء، ماء، هيئة، مسؤول", "البطارية 85% فقط", "الساعة 12:30 ليلًا", "الجناح (1): الاستقبال",
    "اضغط Shift للركض", "«العيّنة صفر» هربت!", "هل تسمعني؟", "النسبة 3.5 من 10", "100%", "من 5-10 دقائق", "مستشفى على مدى",
    "اضغط F11 لملء الشاشة", "الأميبا Amoeba proteus كائن", "بكتيريا E. coli في العيّنة", "ـ تطويل ـــ هـ",
]
for f in sorted((root / "src").glob("*.cpp")):
    if f.name == "ArabicShaper.cpp":
        continue
    code = re.sub(r"//.*", "", f.read_text(encoding="utf-8"))
    for s in re.findall(r'"((?:[^"\\]|\\.)*)"', code):
        if re.search("[ء-ي]", s):
            lines += [p for p in s.split("\\n") if p.strip()]

out = subprocess.run([root / "build" / "shape-dump"], input="\n".join(lines) + "\n",
                     capture_output=True, text=True, check=True).stdout.splitlines()
bad = 0
for text, got in zip(lines, out, strict=True):
    got = [int(x, 16) for x in got.split()]
    want = reference(text)
    if got != want:
        bad += 1
        print("مختلف:", text, "\n  got ", [hex(x) for x in got], "\n  want", [hex(x) for x in want])
print(f"{len(lines) - bad} من {len(lines)} مطابقة لـ fribidi")
sys.exit(bad != 0)
