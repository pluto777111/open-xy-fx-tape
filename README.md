# fx+tape for OP–XY

Split the OP–XY's keyboard on the Tape page so one side plays Punch-in FX and the other plays Tape. Use both sides at once to scrub and punch effects with two hands.

## Perform from Tape

- Press **Shift + plus** on Tape to toggle the split. Pick **12 FX / 12 Tape** or **19 FX / 5 Tape** with **encoder 3 click** in the layout picker.
- **Shift + M1/M2** steps backward or forward through the 12 saved FX pages directly on Tape. An FX key or Tape key you already hold keeps playing its original assignment until release.
- Hold **AUX** and press **minus/plus** to step through scenes. Hold **AUX** and tap a piano key to jump directly. The ten black keys select scenes **1–10** from left to right. The fourteen white keys select scenes **11–24**, starting at the lower **F**. Both shortcuts use the Arranger's normal timing.
- Outside the picker, **plus/minus** still shifts the Tape octave. **Shift + turn encoder 1** adjusts custom FX intensity when no Tape key is held. Tilt and pitch bend are available to effects that use them.
- Hold **Shift** and a **Tape key**, then turn a Tape control or send to save a lock. Hold a Tape key and press **Shift + minus** to clear its locks. MIDI notes **53–76** on the Tape track follow the split.

## Assign FX and choose target tracks

1. Press **Shift + minus** to open the picker. Press an FX-side key to choose the slot you want to edit. Pressing a Tape-side key before choosing an FX slot selects an FX page.
2. In **M1**, press **plus/minus** to move the catalogue one octave at a time. The displayed ranges are FX **1–24**, **13–36**, **25–48**, and **37–49**. Press a keyboard key to assign and audition the displayed effect. Slots 1–24 are stock, and slots 25–49 are custom.
3. To edit targets, select the FX slot and press **M2**. The FX picker shows **M2 Track Routing** in the upper left when a slot is selected. Use the eight physical keys labelled **1–8**. They are **F♯, G♯, A♯, C♯, D♯**, then **F♯, G♯, A♯** in the upper octave. The dim row under **Targets** shows a number for each enabled track and a dash for each disabled track. Tap those keys to turn their tracks on or off for the selected FX slot. The first press replaces the default group with that one track. **M4** restores the effect's default target. **M1** returns to effect selection.
4. Press **M3** in the picker to edit track roles. The same eight keys cycle the corresponding track between **Auto**, **Drums**, and **Tonal**. Auto uses the firmware's engine classification. Roles are shared across performance pages.
5. Press **Shift + minus** to leave the picker and save. Existing layouts and Tape locks are loaded in their original formats. Track targets and custom assignments are stored per slot and page.

The custom catalogue includes **Step Loop, Stereo Bounce, Filter Throw, and Omni Sweep** in its last four slots. Master effects such as Clip, Gain, Squash, and Master Sweep act on the whole mix. The picker marks these as **master**. FX I/II Throws raise only the selected instrument tracks' send amounts. [Open-XY Punch-in FX draft](https://github.com/etcetc000/open-xy/pull/551)

Stock calls are preserved for regular instrument Punch-in controls. The fx+tape keys are intended for live performance, and their custom assignments do not write events to the stock Punch-in sequencer. USB backing can be edited on the Tape side when the separate USB Tape route is present in your build. [USB Monitor and Tape Send](https://github.com/pluto777111/opxy-tape-usb-monitor)

**Omni Sweep (FX 49)** is under **37–49**, on the upper **F**, the 13th piano key from the left. Assign it to an FX key and choose tracks with **M2**. Back on Tape, hold the FX key, then hold **Shift** and turn **encoder 1**. Turn left to lower each target's cutoff or right to raise it from its current setting. With no turn, the effect adds no offset. Release the FX key to restore the cutoff. Use tracks with an audible filter setting.

## Test Stereo Bounce on track 2

1. Start a loop with a sound on instrument track 2 and a different sound on another track. Use headphones or stereo speakers.
2. In **Aux 6 → Tape**, turn on fx+tape with **Shift + plus** if needed. Press **Shift + minus** to open the picker and tap the **leftmost FX-side key**. That's the performance key you're assigning.
3. Press **M2**, then **M4** to reset any saved targets on that key. Tap the physical key labelled **2** (the lower **G♯**, second black key from the left). The Targets row should show **2** with a dash in every other position.
4. Press **M1** and tap **plus** until the catalogue shows **25–48**. Tap the **second piano key from the right** (upper **D♯**). This assigns **FX 47, Stereo Bounce**, to the performance key from step 2.
5. Press **Shift + minus** to save and go back to Tape. Hold that leftmost FX-side key. Track 2 should move left and right while the other track stays put. Release the key to restore track 2's pan.

Stereo Bounce and Omni Sweep start with zero targets when cleared with **M4**. The Targets row shows dashes until a track is selected. Existing explicit targets are still loaded.

With **25–48** displayed, these are the last three assignments on the physical keyboard.

| Effect | Number | Source key |
| --- | --- | --- |
| Step Loop | 46 | Upper D, third from the right |
| Stereo Bounce | 47 | Upper D♯, second from the right |
| Filter Throw | 48 | Upper E, rightmost |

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

The SDK patch contains the keyboard router, per-track Punch-in routing, encoder and MIDI hooks, and display artwork. The host fixtures cover octave browsing, role and target editing, switching pages while a key is held, and simultaneous Tape playback. Custom effects build on michinger’s second-bank draft. The extension selects the adapter with `"keyboard_split": true`. The previous patch remains available for earlier checkouts. [Earlier SDK patch](patch/open-xy-0.0.8-fx-tape.patch)

## Omnifilter Relative

**Omnifilter Rel** adds signed cutoff, resonance, attack and release offsets to selected tracks. Each **0%** means the track plays its own value. Targets are saved with the project. The module can be built on stock Open-XY 0.0.8 by itself, or added to this pack by including `--machine ../open-xy-fx-tape/omnifilter-relative` in the build command. [Omnifilter Relative controls and standalone build](omnifilter-relative/README.md)

## License

MIT. See [LICENSE](LICENSE).
