#!/usr/bin/env python3
"""Test of the named-static-copy rule in match_rules (<static>_<address>): python3 scripts/test_static_copies.py

Builds objdiff-shaped symbols (retail and compiled) and checks that the right copy is accepted and that a wrong
colour, or the right colour at another unit's address, is refused."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match_rules

# two units' copies of two colours
match_rules._symbol_address("x")
match_rules._sym_addrs.update({
    "OverlayRed_002CC390": 0x2CC390, "OverlayOrange_002CC380": 0x2CC380,
    "OverlayRed_002CC3C0": 0x2CC3C0, "OverlayRed_002CC3F0": 0x2CC390,      # the last one: name and address disagree
})


def symbol(texts, flagged=()):
    rows = []
    for i, t in enumerate(texts):
        r = {"instruction": {"address": str(i * 4), "formatted": t}}
        if i in flagged:
            r["diff_kind"] = "DIFF_ARG_MISMATCH"
        rows.append(r)
    return {"address": "0", "match_percent": 90.0, "instructions": rows}


def matches(retail, built):
    bad = [i for i, (a, b) in enumerate(zip(retail, built)) if a != b]
    return match_rules.compare(symbol(retail, bad), symbol(built, bad))[0]


def pair(name, reg="a2"):
    return ["lui %s, %%hi(%s)" % (reg, name), "swc1 fv0, %%lo(%s)(%s)" % (name, reg)]


built = pair("OverlayRed")
cases = [
    ("the unit's own copy of the colour", pair("OverlayRed_002CC390"), built, True),
    ("the placeholder, as before", pair("D_002CC390"), built, True),
    ("a wrong colour", pair("OverlayOrange_002CC380"), built, False),
    ("a wrong colour at the right address", pair("OverlayOrange_002CC380"), pair("OverlayYellow"), False),
    ("another unit's copy where this one is established",
     pair("OverlayRed_002CC390") + pair("OverlayRed_002CC3C0", "a3"), built + pair("OverlayRed", "a3"), False),
    ("another unit's address in a raw row",
     pair("OverlayRed_002CC390") + ["addiu a0, v0, -0x3c40"], built + ["addiu a0, v0, %lo(OverlayRed)"], False),
    ("this unit's address in a raw row",
     pair("OverlayRed_002CC390") + ["addiu a0, v0, -0x3c70"], built + ["addiu a0, v0, %lo(OverlayRed)"], True),
    ("a name whose suffix is not its address", pair("OverlayRed_002CC3F0"), built, False),
]
failed = 0
for what, retail, compiled, want in cases:
    got = matches(retail, compiled)
    failed += got != want
    print("%-4s %-52s %s" % ("ok" if got == want else "FAIL", what, "accepted" if got else "refused"))
sys.exit(1 if failed else 0)
