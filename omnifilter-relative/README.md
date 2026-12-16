# Omnifilter Relative for OP–XY

Open **Aux 4 → CV** (track 12). Press **Shift + M1** to choose **Omnifilter Rel**. Hold **Shift** and press **track 4** on the Aux page to open presets, then choose **Neutral**. On **M1**, the four encoders control cutoff, resonance, attack, and release. Every **0%** leaves the track's own value in place. Each turn moves from that track's own current value toward the corresponding end of its range. Positive release lengthens the release time. The track's envelope and filter settings determine how audible the movement is.

- Press **M2** to select tracks **1–4**, or **M3** for tracks **5–8**.
- Click the four encoders in order to toggle those tracks. Clockwise enables the corresponding track. Counterclockwise disables it.
- Press **M1** to return to the four offsets. The row below the artwork shows enabled track numbers. The mask is saved with the project.

The original Omnifilter keeps its own machine ID and preset behavior in builds with both editions. Omnifilter Relative is based on Max Mockett's MIT-licensed Omnifilter. [Original module](https://github.com/mmockett/OP-XY-ModFX)

## Build by itself

Use the Open-XY **0.0.8** SDK at commit `234a769bc985f2af1344799e4b6874141d20b373`, Python 3.11+, and your own stock OP–XY **1.2.1** image. From the SDK checkout, with the FX + Tape repository cloned alongside it, run:

```sh
python3 sdk.py toolchain fetch
python3 sdk.py test --machine ../open-xy-fx-tape/omnifilter-relative
python3 sdk.py build --machine ../open-xy-fx-tape/omnifilter-relative --stock-os /path/to/stock/os.ldr --profiling off --out /path/to/new-build
```

For an existing collection, pass its `layout.json` when rebuilding so projects keep their machine IDs. Install the generated `candidate/` with the SDK's documented device transfer. [Open-XY build guide](https://github.com/etcetc000/open-xy/blob/234a769bc985f2af1344799e4b6874141d20b373/docs/build.md)
