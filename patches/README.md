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
