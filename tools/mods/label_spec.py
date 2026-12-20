"""Write the PoR label spec for textgfx.py from a short text list (rows of words per texture).

usage: label_spec.py SRC_DIR OUT.json
  SRC_DIR: the original window textures as PNG (names as in texkeys.tsv "png").
Labels with several words per row (chapter titles, stat header sheets) become "parts" entries:
rows are split at the widest empty-row gaps, words at the widest empty-column gaps of the
texture's alpha, so every word gets its own box (and its own fitted position and size).
Single words per row stay "lines" entries.
"""
import sys, json, os
import numpy as np
from PIL import Image

PAL = ["optima", "gill", "avenirm"]  # double-storey a: no Futura
CH = ["Prologue: Mercenaries", "Ch. 1: The Battle Begins", "Ch. 2: Rescue", "Ch. 3: Pirates Aground",
      "Ch. 4: Roadside Battle", "Ch. 5: Flight!", "Ch. 6: A Brief Diversion", "Ch. 7: Shades of Evil",
      "Ch. 8: Despair and Hope", "Ch. 9: Gallia", "Ch.10: Prisoner Release", "Ch.11: Blood Runs Red",
      "Ch.12: A Strange Land", "Ch.13: A Guiding Wind", "Ch.14: Training", "Ch.15: The Feral Frontier",
      "Ch.16: The Atonement", "Ch.17: Day Breaks", "Ch.18: Crimea Marches", "Ch.19: Entrusted",
      "Ch.20: Defending Talrega", "Ch.21: Without a King", "Ch.22: Solo", "Ch.23: The Great Bridge",
      "Ch.24: Battle Reunion", "Ch.25: Strange Lands", "Ch.26: Clash!", "Ch.27: Moment of Fate", None,
      "Ch.28: Twisted Tower", "Endgame: Repatriation"]
L = {}  # name -> (rows of words, style)
gold = dict(font=PAL, outline=1)
for i, t in enumerate(CH, 1):
    if t:
        a, b = t.split(": ", 1)  # Ch.20 is set without the gap: one word
        words = [[t.replace(": ", ":")]] if i == 21 else [[a + ":", b]]
        L[f"window_chapter2_chap{i}_0"] = (words, dict(font=PAL, shadow=[1, 1]))
for n, t in (("epi", "Epilogue"), ("nodata", "No Data"), ("trial", "Trial Map"), ("tut", "Chapter")):
    L[f"window_chapter2_chap_{n}_0"] = ([[t]], dict(font=PAL, shadow=[1, 1]))
for i, t in ((2, "Armory"), (3, "Support"), (4, "Shop"), (5, "Antiques"), (6, "Convoy"), (7, "Forge"),
             (8, "Skills"), (9, "Items"), (11, "Experience"), (12, "Info")):
    L[f"window_kyoten_title_en_{i}"] = ([[t]], gold)
for n, t in (("illustroom_1", "Illustrations"), ("movieroom_2", "Movie"), ("soundroom_1", "Sound Room"),
             ("trialmenu_1", "Trial Map")):
    L["window_" + n] = ([[t]], gold)
L["window_butai_en.cmp_butai_en_17"] = ([[t] for t in ("Base Data", "Unit Stats", "Equipment Data",
    "Personal Data 1/2", "Personal Data 2/2", "Weapon Level", "Conversation", "Skill", "Animation")], gold)
L["window_butai_en.cmp_butai_en_3"] = ([["Class", "Lv", "Exp", "HP", "Max"], ["Str", "Mag", "Skill", "Sp", "Lck", "Def", "Res"],
    ["Eqp", "Atk", "Hit", "Avo"], ["Crit", "Ddg", "Rng", "Mv", "Cn", "Wt"], ["Trv", "Cd"],
    ["Swd", "Lnc", "Axe", "Bow", "Fire", "Th", "Wd", "Stf"], ["Conv"], ["Skill"], ["Class", "Anim"]], dict(font=PAL))
L["window_butai_en.cmp_butai_en_4"] = ([[t] for t in "Name Class Lv Exp HP Max Str Mag Skill Sp Lck Def Res Eqp Atk Hit Avo Crit Ddg Rng Mv Cn Wt Trv Cd Swd Lnc Axe Bow Fire Th Wd Stf Conv Skill Anim".split()], dict(font=PAL))
small = dict(font=["rounded", "arialb", "gill", "optima"], outline=1)
for i, t in ((8, ["Cond"]), (9, ["Next", "Unit"]), (10, ["Other", "Unit"]), (11, ["Map Menu"]), (12, ["Map Menu"]),
             (13, ["Move"]), (14, ["Status"]), (15, ["Range: On"]), (16, ["Range:", "Off"]), (17, ["Show Range"]),
             (18, ["Order"]), (19, ["Back"]), (20, ["End"]), (21, ["Cancel"]), (22, ["Help"])):
    L[f"window_ctrlinfo.cms_{i}"] = ([[w] for w in t], small)
L["window_terrain_en_5"] = ([[t] for t in ("Defeat Boss", "Seize", "Rout", "Defense", "Survive", "Escape", "Arrive",
                                           "Protect Ike", "???")], dict(font=PAL, shadow=[1, 1]))
L["window_terrain_en_7"] = ([["Turns"]], dict(font=PAL, shadow=[1, 1]))
L["window_onbt.cms_9"] = ([["NO DAMAGE!"]], dict(font=["timesb", "georgiab", "palab"], outline=1))
L["window_onbt.cms_10"] = ([["MISS!"]], dict(font=["timesb", "georgiab", "palab"], outline=1))

MINGAP = 6  # px: narrower word gaps are not found reliably; such a row is fitted as one line

def spans(mask, n, words=None):
    """n runs of True -> [(start, end)]. Rows: cut at the n-1 widest gaps. Words: cut at the gap
    nearest to where the text's character counts put each word boundary (a word gap can be
    narrower than a gap inside a title, "Ch.15: The Feral Frontier")."""
    idx = np.nonzero(mask)[0]
    gaps = [(idx[i + 1] - idx[i], i) for i in range(len(idx) - 1) if idx[i + 1] - idx[i] > 1]
    if words is None:
        cut = sorted(i for _, i in sorted(gaps, reverse=True)[:n - 1])
    else:
        tot = sum(len(w) + 1 for w in words) - 1; x0, x1 = idx[0], idx[-1] + 1; cut = []; c = 0
        for w in words[:-1]:
            c += len(w) + 1; want = x0 + (x1 - x0) * (c - 0.5) / tot
            cand = [(abs((idx[i] + idx[i + 1]) / 2 - want), g, i) for g, i in gaps if g >= MINGAP and i not in cut]
            if not cand: return None
            cut.append(min(cand)[2])
        cut.sort()
    out, s = [], idx[0]
    for i in cut: out.append((s, idx[i] + 1)); s = idx[i + 1]
    out.append((s, idx[-1] + 1))
    return out if len(out) == n else None

def main(src, dst):
    spec = {}
    for name, (rows, style) in L.items():
        p = os.path.join(src, name + ".png")
        if not os.path.exists(p): print("missing", name); continue
        a = np.asarray(Image.open(p).convert("RGBA"))[..., 3] > 127
        if all(len(r) == 1 for r in rows):
            spec[name] = dict(style, lines=[r[0] for r in rows]); continue
        if len(rows) == 1 and spans(a.any(0), len(rows[0]), rows[0]) is None:  # e.g. "Ch.15: The Feral Frontier"
            spec[name] = dict(style, lines=[" ".join(rows[0])]); continue
        ys = spans(a.any(1), len(rows)); parts = []
        if ys is None: print("rows?", name); continue
        H, W = a.shape
        for (y0, y1), words in zip(ys, rows):
            xs = spans(a[y0:y1].any(0), len(words), words)
            if xs is None: print("words?", name, words); break
            for (x0, x1), w in zip(xs, words):
                parts.append(dict(box=[int(max(0, x0 - 1)), int(max(0, y0 - 1)), int(min(W, x1 + 1)), int(min(H, y1 + 1))], text=w))
        else:
            spec[name] = dict(style, parts=parts)
    json.dump(spec, open(dst, "w"), indent=1)
    print(len(spec), "labels")

if __name__ == "__main__":
    main(*sys.argv[1:3])
