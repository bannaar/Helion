# Driftjack art prototype v1

**Proposed local prototype, for owner visual review.** This is not production-art
or canon approval. The technical `SIDEWINDER` hull ID, gameplay geometry, prices,
slots, statistics, collisions and server rules are unchanged. Twin pictured
engine housings are cosmetic; they add no equipment or capability.

The new source was made with the built-in `image_gen` tool using the exact
[text prompt](PROMPT.txt). The existing starter archive sheet was inspected as
reference only; no archive image was supplied to generation, cropped, traced,
copied into these files or admitted to runtime. Its unresolved rights remain
unchanged. No Elite/EVE image, external font or third-party asset is included.
This records origin and authorized prototype use, not a blanket copyright,
commercial-use or exclusivity determination. Production admission is a later
owner decision.

The [provenance manifest](PROVENANCE.json) records source/runtime hashes and
dimensions. `driftjack-source.png` is the unmodified 1254×1254 RGBA generated
master, editable as a flat raster. There is no layered/vector/3D master claimed.
The runtime derivative is `native/assets/prototypes/driftjack-v1.bmp`: standard
128×128 BMP V4 with explicit alpha masks, 65,658 bytes; nominal GPU RGBA storage
65,536 bytes. Only the runtime derivative is copied into client build/install
trees. The master, prompt and authoring script stay separate.

Recreate the derivative with an existing Pillow-equipped authoring environment:

```sh
python3 art/prototypes/driftjack/prepare_runtime.py \
  art/prototypes/driftjack/driftjack-source.png \
  native/assets/prototypes/driftjack-v1.bmp
```

Pillow is an offline authoring tool, not a new client/server/CMake dependency.
No package installation is required to build or use the committed derivative.
The source's almost-opaque body (mostly alpha 253) is made fully opaque in the
derivative at alpha 248–255; alpha 0–4 specks are cleared. Intermediate edge
coverage remains antialiased. The generated master is never overwritten.

Source top points along local +Y. The existing CCW yaw and chase camera apply
unchanged. Square pixels map uniformly to a 37×37 world-space visual quad,
forward/aft +24/−13, pivot `(0.5,24/37)` in top-origin UV. Render-only width 37
replaces the old arrow width 32; gameplay collision/target geometry is unchanged.
Two aft nozzle anchors use UV `(0.335,0.955)` and `(0.665,0.955)`. Runtime pixels
are premultiplied once before linear filtering to avoid transparent-edge fringes.
No mipmaps or per-frame asset decoding are used.

The core client uses the sprite only for the player's `SIDEWINDER` model. It
looks beside its executable in `assets/`, then at the existing prefix-relative
`../share/helion/prototypes/` location. A missing, corrupt or oversized image
retains the existing geometry; other hulls and the legacy renderer retain their
existing drawings. Only a fixed-size, fixed-layout BMP is accepted, before SDL
decoding. GPU/context failures still follow the existing renderer failure path.

Limitations: a flat lit raster with small-scale detail loss, no equipment-specific
appearance or 3D relighting; simple procedural prototype exhaust rather than
finished VFX; no new art in legacy or other world objects. Source/runtime image
previews and genuine gameplay captures must remain clearly labelled separately.
See [execution and verification](../../../docs/development/DRIFTJACK_ART_PROTOTYPE.md).
