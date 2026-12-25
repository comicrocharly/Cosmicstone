# Local module patches

The community modules in `~/qmk_userspace/modules/` are plain copies (not a git repo),
so they get **overwritten** whenever the modules are updated. Local fixes are kept here
as `.patch` files — re-apply them after each module update, then rebuild.

## `bk_pointing_device_eeprom_reinit.patch`

- **Module:** `Bastardkb/bk_pointing_device`
- **File:** `modules/Bastardkb/bk_pointing_device/bk_pointing_device.c`

### Problem
On RP2040 the trackball/pointer config (DPI table) lives in a wear-leveling flash region
that does **not** reliably survive a power cycle (unplug/replug). On reconnect the config
reads back as garbage, the `has_copied_qmk_config` flag looks set, so the firmware skips
`bkpd_modes_init()` and the DPI table stays uninitialized -> **dead trackball** until the
next `QK_CLEAR_EEPROM`.

### Fix
Add `bkpd_config_sane()` and rebuild the DPI/mode table on first boot **or** whenever the
persisted config is corrupt. The trackball now survives reconnects without an EEPROM clear.
A valid customized DPI is still kept; only a corrupt/erased table is rebuilt.

### Apply (from `~/qmk_userspace`)
```sh
patch -p1 < /path/to/Cosmicstone/patches/bk_pointing_device_eeprom_reinit.patch
# then rebuild: qmk compile -kb cosmicstone -km default
```

### Upstream
Bug in `Bastardkb/qmk_modules` (its EEPROM management is flagged with
`TODO: replace with per-module memory management` and the size `_Static_assert`s are
commented out). Worth reporting upstream for a proper fix.

## `bk_pointing_device_dragscroll_custom.patch`

- **Module:** `Bastardkb/bk_pointing_device`
- **File:** `modules/Bastardkb/bk_pointing_device/bk_pointing_modes.c`

### What it changes
1. **Slower drag-scroll:** `BK_POINTING_DEVICE_DRAGSCROLL_BUFFER_SIZE` 30 → 16
   (~0.8 mm of trackball movement per scroll step instead of ~1.5 mm).
2. **Dominant-axis scrolling:** only the axis with the larger absolute movement
   scrolls; the minor axis is ignored and both buffers are cleared when a step
   fires. This removes the "sideways scroll while moving vertically" cross-talk
   caused by the two independent thresholds in the upstream version.

### Apply (from `~/qmk_userspace`)
```sh
patch -p1 < /path/to/Cosmicstone/patches/bk_pointing_device_dragscroll_custom.patch
# then rebuild: qmk compile -kb cosmicstone -km default
```

## Drag-scroll toggle usage (keymap, no module patch needed)

The module ships **toggle** keycodes next to the hold ones (odd keycode = toggle,
see `introspection.h`): `DRG_TOG` (0x7E07) is the toggle version of `DRGSCRL`
(0x7E06, hold-to-enable).

The keymap uses `DRG_TOG` on the NAV layer (position of X in the base row):

1. Toggle the NAV layer on.
2. Press the X-position key once → drag-scroll mode **latches on** (stays on
   after release, no key needs to be held, NAV can be toggled off).
3. Move the trackball to scroll (dominant axis only).
4. Press the same key again → drag-scroll off, cursor back to normal.

The BASE layer keeps `KC_X` so the letter "x" can still be typed.
