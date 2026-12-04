# Third-Party Notices

This repository contains both first-party InvariantFS components and third-party
codec payloads / helper tools.

## 1. First-Party Code (`GPL-2.0-only`)

Unless explicitly noted otherwise inside a file or pack manifest, all original
code and metadata authored for **InvariantFS-registry** is licensed under the
**GNU General Public License v2.0 only (`GPL-2.0-only`)** — see [LICENSE](LICENSE).

This covers:
- `tools/` (`invfs-pack.c`, `gen-index.py`, build, packaging, and test scripts)
- `include/` (`ivpack_api.h`, `ivpack_impl.h`)
- `schema/` (`codecpack.schema.json`, `index.schema.json`)
- `docs/` and `README.md`
- Pack `manifest` files, `sha256` files, and first-party helper sources under
  `codecpacks/` (`ext4fs.c`, `fatfs.c`, `iso9660.c`, `jxlest.c`, `ntfs.c`,
  `p7z.c`, `qcow2.c`, `rawdisk.c`, `vdi.c`, `wim.c`, `xfs.c`, `raw_image.py`,
  `splt.py`, and `ape/1.1.0/payload/wrap-wide.c`)

## 2. Third-Party Payloads and Standalone Helper Binaries

Vendored source archives under `codecpacks/*/*/payload/` and standalone CLI
helper binaries (`bin/*` and `.ivpack` bundles) remain under their **respective
upstream licenses**. They are **not** relicensed under `GPL-2.0-only`, and the
InvariantFS engine invokes them strictly out-of-process as standalone CLI tools
(`fork` + `exec`, never linked into the `GPL-2.0-only` engine binary).

| Pack | Version | Upstream Component | Upstream License | Notes / Provenance |
|---|---|---|---|---|
| `ape` | `1.1.0` | Monkey's Audio SDK (`MAC_1295_SDK.zip`, v12.95) | `BSD-3-Clause` | Copyright 2000–2026 Matthew T. Ashland (`License.txt` inside archive). Build shim `wrap-wide.c` is `GPL-2.0-only`. |
| `flacr` | `1.1.0` | FLAC (`flac-1.5.0.tar.xz`, v1.5.0) | `GPL-2.0-or-later` (`flac` CLI); `BSD-3-Clause` (`libFLAC`); `GFDL-1.3` (docs) | Copyright 2000–2009 Josh Coalson, 2011–2025 Xiph.Org Foundation (`COPYING.*` inside archive). |
| `nbli` | `1.0.0` | NBLI prototype (`nbli-6561fc8.tar.gz`, commit `6561fc8`) | `GPL-3.0-only` | Copyright WangXuan95 (`LICENSE` inside archive). Executed out-of-process only (`fork+exec`); never linked with `GPL-2.0-only` code. |
| `wavpack` | `1.1.0` | WavPack (`wavpack-5.8.1.tar.xz`, v5.8.1) | `BSD-3-Clause` | Copyright 1998–2025 David Bryant (`COPYING` inside archive). |
| `7z-tools` | `1.0.0` | 7-Zip (`7zz`, v26.05) | `LGPL-2.1-or-later` and `BSD-3-Clause` (with upstream unRAR restriction where applicable) | Copyright 1999–2026 Igor Pavlov. Standalone CLI helperpack. |
| `jxl-tools` | `1.0.0` | libjxl (`cjxl`, `djxl`, v0.12.0) | `BSD-3-Clause` | Copyright the JPEG XL Project. Standalone CLI helperpack. |

## 3. Vendored Signing Primitives (`tools/sig/`)

- `tools/sig/ed25519.c`, `tools/sig/ed25519.h` — TweetNaCl 20140427 (Public Domain; Daniel J. Bernstein et al.), with thin InvariantFS hex/API wrappers (`GPL-2.0-only`).
- `tools/sig/blake3*.c`, `tools/sig/blake3*.h` — BLAKE3 reference C implementation (`CC0-1.0 OR Apache-2.0`).
- `tools/sig/pack_sig.c`, `tools/sig/pack_sig.h`, `tools/ivpack-sign.c` — first-party InvariantFS code (`GPL-2.0-only`).

## 4. Source Code Availability

For fat packs bundling copyleft binaries (`flacr`, `nbli`), as well as `ape` and
`wavpack`, the exact corresponding upstream source archives used to build the
static binaries are colocated under `codecpacks/<name>/<version>/payload/` and
pinned by `payload.sha256` in each pack's `manifest`.
