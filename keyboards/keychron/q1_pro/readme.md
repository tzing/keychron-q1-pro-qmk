# Keychron Q1 Pro hardware test

Record the commit, image name, host OS, connection mode and whether the cable
was attached for each test.

## Before flashing

1. Save your current VIA layout, macros and knob assignments. Keep a copy of the
   previous firmware outside the build directory. A firmware backup alone cannot
   restore EEPROM settings.
2. Match your physical Q1 Pro to the build target. Use the VIA image to test
   remapping or the default image to isolate problems with saved settings.

   | Layout | Target | USB product ID | VIA definition |
   | --- | --- | --- | --- |
   | ANSI | `ansi_knob` | `0x0610` | [ANSI](via_json/q1_pro_ansi_knob.json) |
   | ISO | `iso_knob` | `0x0611` | [ISO](via_json/q1_pro_iso_knob.json) |
   | JIS | `jis_encoder` | `0xA612` | No JIS JSON included |

3. Follow the [build instructions](../../../AGENTS.md#build-and-verify) and
   check the DFU suffix. To enter STM32 DFU, connect USB, switch to Off, hold
   the physical reset button under the space bar and switch to Cable. Release
   the button when the bootloader appears. Flash the matching binary using QMK
   Toolbox. Leave USB connected until the flash completes.

## Test the stock layout first

- [ ] In Cable mode, test every key in a host keyboard tester, including modifiers,
      simultaneous keys and releases. VIA's raw matrix view is disabled.
- [ ] Switch between Mac and Windows. Check the base modifier order, Fn layer,
      media controls and F keys. Power cycle in each switch position.
- [ ] Check volume in both directions, knob press for mute, Fn + turn for
      brightness, RGB effects, Caps Lock and the low brightness cutoff.
- [ ] In Bluetooth mode, try existing pairings first. Tap Fn + 1, 2 or 3 to
      change host. Hold for over two seconds only to pair a slot you can replace.
      Check reconnection after host sleep and after switching to Cable and back.
- [ ] Unplug USB. Check Fn + B and backlight timeout (10 minutes connected,
      40 seconds disconnected). Test sleep after the lights go out and again
      after more than two hours. Wake with a home-row key, then repeat with
      another row. Record lost or repeated keys. Retest the knob and OS switch.
- [ ] Connect and disconnect USB while typing over Bluetooth. Check for duplicate
      reports, stuck modifiers and unexpected mode changes.
- [ ] With VIA over USB, remap one key and a knob direction. Reconnect power and
      confirm both changes persist. Restore those assignments after testing.

The mode switch on C15 shares STM32 EXTI15 with matrix row A15. The matrix
owns that wake interrupt. If switching modes while asleep, press a key to wake
the board before checking the new mode.

## VIA settings and rollback

Check custom keycodes before importing a saved layout.

| Function | VIA keycodes |
| --- | --- |
| Task View through Siri | `0x7E06–0x7E0A` |
| Bluetooth hosts 1–3 | `0x7E0B–0x7E0D` |
| Battery level | `0x7E0E` |

If input or reconnection fails, return to Cable mode. Use the physical reset
procedure above to flash a working image for your layout. Restore the matching
VIA export and check both layers for each OS.
