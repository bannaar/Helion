# Kepler scene prototype v1

Proposed local art for owner visual review; no canon or production admission.
The unchanged Driftjack from the unpublished `d26cd19` prototype is retained.

Four separate text-only built-in `image_gen` calls produced the original masters:
one Kepler station and three complementary asteroids. Exact `*-PROMPT.txt` files
and unmodified `*-source.png` flat RGBA rasters are retained here. No archive,
franchise reference or third-party image was provided. These are editable flat
rasters; layered/vector/3D masters are not claimed. This provenance does not
assert exclusive rights or blanket commercial clearance. See
[hashes, dimensions and usage status](PROVENANCE.json).

Runtime uses a 256px station and three 128px asteroids in
`native/assets/prototypes/`, with explicit-alpha BMP V4 format. Recreate with
the existing Pillow-equipped authoring environment (no runtime/build dependency):

```sh
python3 art/prototypes/kepler-scene/prepare_runtime.py \
  art/prototypes/kepler-scene/kepler-source.png \
  native/assets/prototypes/kepler-v1.bmp --side 256
python3 art/prototypes/kepler-scene/prepare_runtime.py \
  art/prototypes/kepler-scene/asteroid-a-source.png \
  native/assets/prototypes/asteroid-a-v1.bmp
```

Repeat the latter for b/c. Lanczos resizing and the existing prototype alpha
normalization retain opaque bodies, transparent gutters and antialiased edges.
Runtime premultiplies once before linear filtering with clamped texture edges.
Only the small derivatives are copied into client build/install trees. Images
are loaded once, independently bounded to 128/256px before SDL decoding; each bad,
missing or oversized asset preserves its original procedural-object fallback.
Every texture/buffer/VAO/program is released with the existing core context.

The station's 128×128 world quad is centered on Kepler's existing `(0,0)` marker.
Its solid central service collar is decorative, not an enterable hangar; the
live docking cross/ring overlays that collar. There is no change to 85-unit
docking range, station location or collision rules. Cinder retains its old art.
Each asteroid quad has side `2 * authoritative radius`, centered on its existing
position, with variant `index % 3`. Source lighting stays fixed in world space;
the chase camera rotates the whole scene. Depletion dims the image and removes
the unchanged resource indicator. No resources, boundaries or simulation change.

Four new textures occupy 458,752 nominal RGBA bytes; together with the unchanged
ship and font, total nominal storage is 542,720 bytes across six textures. Actual
driver allocation/residency is not measured by that count. Stars use 480 seeded,
subdued static quads, no image, animation, simulation input or per-frame decode.
The old grid is a local flight-only B toggle, default off and never persisted.
The larger outfitting preview uses the same Driftjack pixels, outside labels and
actions; it does not add a new control or change existing hitboxes.

Flat lighting, detail loss at gameplay scale, procedural Cinder/NPC/contact art
and simple ship plumes remain deliberate prototype limitations. Legacy retains
procedural world art and raw diagnostic console; its maintained currency
captions say GSC. Graphical label changes are separate from protocol IDs.
See [milestone execution](../../../docs/development/KEPLER_SCENE_PRESENTATION.md).
