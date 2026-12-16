# fx+tape for OP–XY

Split the OP–XY's keyboard on the Tape page so one side plays Punch-in FX and the other plays Tape. Use both sides at once to scrub and punch effects with two hands.

## Controls

- On the Tape page, press **Shift + plus** to turn the split on or off. The mode stays on across pages, Stop and project changes.
- Press **Shift + minus** to enter the layout picker. Click **encoder 3** to switch between **12 FX / 12 Tape** and **19 FX / 5 Tape**. Press a Tape key to select a layout, or press a Punch-in key and choose the FX it should play. Layouts are saved on the device.
- Hold **Shift** and a **Tape key**, then turn a Tape control or an FX send to lock its value to that key. Hold the Tape key and press **Shift + minus** to clear its locks.
- The octave keys move the Tape side. MIDI notes **53–76** on the Tape track's channel play the 24 mapped keys.

USB backing audio can be cut up with these controls when the USB Tape route is present in your build. [USB Monitor and Tape send](https://github.com/pluto777111/opxy-tape-usb-monitor)

## Build the standalone package

You need Git, Python 3.11 or newer, and your own stock OP–XY OS **1.2.1** `os.ldr`. Clone this package and the pinned Open-XY **0.0.8** SDK into sibling directories. Store your stock image and build output outside the checkouts.

```sh
git clone https://github.com/pluto777111/open-xy-fx-tape.git
git clone https://github.com/etcetc000/open-xy.git
cd open-xy
git switch --detach 234a769bc985f2af1344799e4b6874141d20b373
git apply ../open-xy-fx-tape/patch/open-xy-0.0.8-fx-tape-current.patch
python3 sdk.py toolchain fetch
python3 sdk.py build --extension ../open-xy-fx-tape/extension/tape_punch_split --stock-os /path/to/stock/os.ldr --profiling off --out /path/to/new-build
```

Use the Open-XY guide to install the entire generated `candidate/` folder and keep a copy of the stock image for recovery. The native build reproduced the firmware byte for byte from a fresh source compilation on Apple silicon. Device testing of this standalone package and Windows validation are pending. [Open-XY build and installation guide](https://github.com/etcetc000/open-xy/blob/234a769bc985f2af1344799e4b6874141d20b373/docs/build.md)

The SDK patch contains the keyboard router, encoder hook, MIDI hooks, and display artwork. The extension selects the adapter with `"keyboard_split": true`. The previous patch remains available for earlier checkouts. [Earlier SDK patch](patch/open-xy-0.0.8-fx-tape.patch)

## License

MIT. See [LICENSE](LICENSE).
