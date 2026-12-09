"""Texture sets (.TDB), material databases (.MDB) and image databases (.IDB) as JSON.

Writes `materials/GAMEDATA/.../<file>.json` for each, and `materials/index.tsv` (file, entries,
textured, the textures' images). Texture names resolve to the BMPs and to the PNGs the
`textures` kind writes (paths relative to assets/extract/). Layouts and keywords:
research/assets/images.md, tools/assets/keywords/{TDB,MDB,IDB}.tsv.

- TDB, `GolTextureSet::load` (src/main/gol_texture_set.cpp): per texture its keywords, the
  GolTexture flags, flip and colour key, and the image (own directory first, as the game's
  current directory; else the same name where the game finds it loaded: `_texture.find_texture`).
- MDB, `GolMaterialDatabase::load` (src/seg2/gol_material_database.cpp): per material the
  ambient and diffuse colours, shading, combiner, filter, opacity, alpha test, blend, the
  GolMaterialSettings flags, and the texture (`GolRenderDevice::findTexture` by name: the TDB of
  the same directory first). What each setting does on the N64: `N64RenderContext::emitMaterial`.
- IDB, `GolImageDatabase::load` (src/seg2/gol_image_database.cpp): per image its flags, colour
  key, colour and BMP (CinemaScene::loadImageSets loads them; the cinema's list names the file).
"""
from __future__ import annotations

import json
from pathlib import Path

import _texture as T
import gol_bin
import jamfs
import textures
from extract import Result

KIND = "materials"
ORDER = 30
DOC = "materials/GAMEDATA/.../<file>.json: TDB/MDB/IDB as JSON, textures resolved to the PNGs; index.tsv"

MDB_NAMES = gol_bin.load_keys("MDB")


def dumps(obj, indent: int = 0) -> str:
    """JSON with one key per line; short lists and records of scalars on one line."""
    pad = " " * indent
    if isinstance(obj, dict):
        if all(not isinstance(v, (dict, list)) for v in obj.values()) and len(json.dumps(obj)) < 100:
            return json.dumps(obj)
        items = [f'{pad} {json.dumps(k)}: {dumps(v, indent + 1)}' for k, v in obj.items()]
        return "{\n" + ",\n".join(items) + f"\n{pad}}}"
    if isinstance(obj, list):
        if all(not isinstance(v, (dict, list)) for v in obj) or \
                all(isinstance(v, list) and all(not isinstance(x, (dict, list)) for x in v) for v in obj) \
                and len(json.dumps(obj)) < 100:
            return json.dumps(obj)
        items = [f"{pad} {dumps(v, indent + 1)}" for v in obj]
        return "[\n" + ",\n".join(items) + f"\n{pad}]"
    return json.dumps(obj)


def _image(bmp: str | None) -> dict:
    if bmp is None:
        return {"bmp": None, "png": None}
    b = T.load_bmp(bmp)
    return {"bmp": bmp, "png": textures.png_path(bmp), "width": b.width, "height": b.height,
            "bpp": b.bpp}


def tdb_json(path: str) -> dict:
    out = []
    d = path.rpartition("/")[0]
    for t in T._tdb(path):
        own = T.bmp_path(t.name, d)
        bmp = T.texture_bmp(t)
        e = {"name": t.name, "keywords": t.keywords, "flags": f"{t.flags:#x}", "flip": t.flip,
             "color_key": list(t.color_key) if t.color_key else None}
        if t.value is not None:
            e["param"] = t.value
        e.update(_image(bmp))
        if bmp and not own:
            e["found_elsewhere"] = True  # the game finds the name already loaded (find_texture)
        out.append(e)
    return {"file": path, "reader": "GolTextureSet::load", "textures": out}


def _blend_name(f: int) -> str:
    return MDB_NAMES.get(0x39 + f, str(f))


def mdb_json(path: str) -> dict:
    out = []
    d = path.rpartition("/")[0]
    for m in T._mdb(path):
        f = m.flags
        e = {
            "name": m.name,
            "keywords": [[MDB_NAMES.get(k, f"k{k:02x}"), *a] for k, a in m.keywords],
            "flags": f"{f:#x}",
            "ambient": list(m.ambient),
            "diffuse": list(m.diffuse),
            "shading": "smooth" if f & 4 else "flat" if f & 2 else "none",
            "combine": "decal" if f & 0x10 else "modulate",
            "filter": "point" if f & 0x800 else "bilinear",
        }
        if f & 0x1000:
            e["opacity"] = m.dst_blend
        if f & 0x40:
            e["alpha_test"] = {"func": m.alpha_func, "ref": m.alpha_ref}
        if f & 0x100:
            e["blend"] = [_blend_name(m.src_blend), _blend_name(m.dst_blend)]
        if m.texture is not None:
            found = T.find_texture(m.texture, d)
            tex = {"name": m.texture}
            if found:
                bmp, t = found
                tex.update({"tdb": t.tdb, "flip": t.flip,
                            "color_key": list(t.color_key) if t.color_key else None})
                tex.update(_image(T.texture_bmp(t)))
            else:
                tex["tdb"] = None
            e["texture"] = tex
        out.append(e)
    return {"file": path, "reader": "GolMaterialDatabase::load", "materials": out}


def idb_json(path: str) -> dict:
    out = []
    d = path.rpartition("/")[0]
    names = gol_bin.load_keys("IDB")
    r = gol_bin.Reader(jamfs.read(path))
    T._expect(r, "key", 0x27)
    n = T._array(r)
    for _ in range(n):
        T._expect(r, "key", 0x27)
        e = {"name": T._expect(r, "str"), "keywords": []}
        flags = 0
        T._expect(r, "{")
        while (tok := r.next())[0] != "}":
            k = tok[1]
            if tok[0] != "key" or k not in names:
                raise gol_bin.DecodeError(f"{e['name']}: unexpected {tok}")
            e["keywords"].append(names[k])
            if k == 0x28:
                flags |= 4
            elif k == 0x29:
                flags = (flags | 8) & ~0x10
            elif k == 0x2A:
                flags = (flags | 0x10) & ~8
            elif k == 0x2B:
                flags |= 0x20
                e["color_key"] = [T._expect(r, "int") for _ in range(3)]
            elif k == 0x2C:
                e["color"] = [T._expect(r, "int") for _ in range(3)]
        e["flags"] = f"{flags:#x}"
        e["flip"] = bool(flags & 4)
        e.update(_image(jamfs.find(f"{d}/{e['name'][:8]}.BMP")))
        out.append(e)
    T._expect(r, "}")
    return {"file": path, "reader": "GolImageDatabase::load", "images": out}


def extract(out: Path) -> Result:
    r = Result()
    rows = ["file\tentries\ttextured\timages"]
    counts = {}
    for ext, conv, key in (("TDB", tdb_json, "textures"), ("MDB", mdb_json, "materials"),
                           ("IDB", idb_json, "images")):
        for path in jamfs.by_ext(ext):
            try:
                j = conv(path)
            except Exception as e:  # noqa: BLE001 - every failure is reported
                r.problems.append(f"{path}: {e}")
                continue
            ents = j[key]
            imgs = []
            for e in ents:
                img = e.get("texture", e)
                if img.get("bmp") is None and (ext != "MDB" or "texture" in e):
                    r.problems.append(f"{path}: {e['name']}: no image for "
                                      f"{img.get('name', e['name'])}")
                if img.get("bmp"):
                    imgs.append(img["bmp"].rpartition("/")[2])
            dest = out / f"{path}.json"
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_text(dumps(j) + "\n")
            rows.append(f"{path}\t{len(ents)}\t{len(imgs)}\t{' '.join(imgs)}")
            counts[ext] = counts.get(ext, 0) + 1
    (out / "index.tsv").write_text("\n".join(rows) + "\n")
    r.summary = ", ".join(f"{n} {e}" for e, n in counts.items())
    return r
