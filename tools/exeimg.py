r"""Conviction_game.exe image for the table generators (gen_x87_sites.py, gen_crt_sites.py).

The exe is the first command-line argument (default: the retail 1.04 install path). The build is
told by the PE timestamp; SUFFIX picks the generated file names, so a run against one build never
overwrites the other build's tables:
  retail 1.04            0x4BF6EA5E   x87_sites.h          crt_sites.h          x87_sites_report.txt
  Ubisoft Connect 2015   0x55DC9376   x87_sites_ubi2015.h  crt_sites_ubi2015.h  x87_sites_report_ubi2015.txt
Same helpers as notes/scripts/nokill-re/pe.py (img, BASE, T0, T1, func_starts, containing), but
without its starts.pkl cache, which is not keyed by exe.
"""
import bisect, struct, sys
import pefile

BUILDS = {0x4BF6EA5E: ("retail 1.04", ""), 0x55DC9376: ("Ubisoft Connect 2015", "_ubi2015")}
EXE = sys.argv[1] if len(sys.argv) > 1 else r"C:\Games\Splinter Cell Conviction\src\system\Conviction_game.exe"
pe = pefile.PE(EXE, fast_load=True)
STAMP = pe.FILE_HEADER.TimeDateStamp
if STAMP not in BUILDS:
    sys.exit(f"{EXE}: unknown build (TimeDateStamp {STAMP:08X})")
NAME, SUFFIX = BUILDS[STAMP]
BASE = pe.OPTIONAL_HEADER.ImageBase
img = pe.get_memory_mapped_image()
text = next(s for s in pe.sections if s.Name.startswith(b".text"))
T0, T1 = BASE + text.VirtualAddress, BASE + text.VirtualAddress + text.Misc_VirtualSize
print(f"{EXE}: {NAME}", flush=True)

_starts = None


def func_starts():
    """Sorted likely function entry points: E8 call targets + .text pointers stored in non-code sections."""
    global _starts
    if _starts is not None:
        return _starts
    s = set()
    t = img[T0 - BASE:T1 - BASE]
    i = t.find(b"\xE8")
    while 0 <= i < len(t) - 5:
        tgt = (T0 + i + 5 + struct.unpack_from("<i", t, i + 1)[0]) & 0xFFFFFFFF
        if T0 <= tgt < T1:
            s.add(tgt)
        i = t.find(b"\xE8", i + 1)
    for sec in pe.sections:
        if sec.Name.startswith(b".text"):
            continue
        a = BASE + sec.VirtualAddress
        d = img[a - BASE:a - BASE + sec.Misc_VirtualSize]
        for i in range(0, len(d) - 3, 4):
            p = struct.unpack_from("<I", d, i)[0]
            if T0 <= p < T1:
                s.add(p)
    _starts = sorted(s)
    return _starts


def containing(va):
    st = func_starts()
    i = bisect.bisect_right(st, va) - 1
    return st[i] if i >= 0 else None
