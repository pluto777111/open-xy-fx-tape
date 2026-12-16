# fx+tape for Open-XY 0.0.8 (OP-XY OS 1.2.1)

fx+tape splits the OP-XY's keyboard on the Tape page. One half plays Punch-in FX and
the other half plays Tape, so you can scrub and punch effects with two hands at once.

> **Experimental.** This changes firmware. It has been run on one OP-XY on OS 1.2.1.
> Keep a copy of your stock `os.ldr`, and use it at your own risk.

## Integrated build update · December 15, 2026

The integrated build retains the split keyboard and its **Shift + plus** toggle, **Shift + minus** layout and edit controls, per-key Tape locks and MIDI notes 53–76. It can also receive USB audio in the Tape buffer when the separate USB Tape send is enabled. The dry USB monitor can play while the Tape keys cut up the buffered audio. [USB Monitor and Tape send](https://github.com/pluto777111/opxy-tape-usb-monitor)

## What it does

- **On/off:** on the Tape page, press **Shift + plus**. The mode stays on across
  pages, tracks, Stop and project changes.
- **Keys:** the 24 keys split into 12 Punch-in FX keys (left) and 12 Tape keys
  (right, starting on F). The octave keys move only the Tape half.
- **Screen:** the Tape page shows `fx+tape`, with a small 2×6 grid underneath showing
  which of the 12 layouts is chosen. Hold Shift to see what minus and plus do.
- **Pick mode (Shift + minus):**
  - press a Punch-in key, then the key whose FX it should play;
  - or press a Tape key to choose layout 1–12.
  - Layouts are saved on the device.
- **Tape locks:** hold a Tape key and turn a Tape knob (or the FX I/FX II send). The
  value is locked to that key in the current layout. Hold a Tape key and press
  Shift + minus to clear its locks.
- **Shift latch:** while holding a Tape key, a tap of Shift keeps Shift held until
  you let go of the last Tape key.
- **MIDI:** notes 53–76 on the Tape track's channel play the 24 keys.

Full details are in the "Tape and Punch-in keyboard split" section of
`docs/extensions.md`, which the patch adds.

## What's here

| Path | What |
| --- | --- |
| `patch/open-xy-0.0.8-fx-tape.patch` | The SDK change, against Open-XY `staging` at 0.0.8 (`e18aa321`) |
| `extension/tape_punch_split/` | The extension that turns it on (`"keyboard_split": true`) |

The SDK change has to live in the SDK, because the firmware hook sites belong to it.
It adds:

- three MIDI-in note hooks to the 1.2.1 profile (and updates the reviewed profile
  hash in `builder/core.mjs`);
- the split adapter (`split_keyboard_stock.hpp`, `split_keyboard_router.hpp`) and
  its public header `opxy/split_keyboard.hpp`;
- the `keyboard_split` field for `extension.json`;
- the header artwork (`split_header.svg`, `split_pick.svg`), packaged only when an
  extension declares `keyboard_split`.

A build without the extension is unchanged, apart from MIDI note-in now passing
through the SDK's hooks on its way to stock.

## Build it

1. Start from Open-XY 0.0.8:

   ```sh
   git clone https://github.com/etcetc000/open-xy.git
   cd open-xy
   git switch -c fx-tape e18aa321
   ```

2. Apply the patch:

   ```sh
   git am /path/to/patch/open-xy-0.0.8-fx-tape.patch
   ```

3. Add the extension to your collection:

   ```json
   "extensions": [ { "path": "/path/to/extension/tape_punch_split" } ]
   ```

   Or pass `--extension /path/to/extension/tape_punch_split` to `sdk.py build`.

4. Build and install as usual (`docs/build.md`). Copy everything in `candidate/`,
   including `content/display/split_header.svg` and `split_pick.svg`.

## Checks run

On a clean 0.0.8 checkout with the patch applied:

- `sdk.py build --extension extension/tape_punch_split` against stock OS 1.2.1;
- `sdk.py test --extension extension/tape_punch_split`;
- the full `tests/` suite: 1573 tests. The patch adds no failures. The 9 that fail on
  macOS fail the same way on clean 0.0.8 (host-compiler clashes in the players,
  device identity, machine records, sample services and voice heap fixtures).

The feature itself was tested on hardware in a larger build with the same split code.

## License

MIT, the same as Open-XY (see `LICENSE`).
