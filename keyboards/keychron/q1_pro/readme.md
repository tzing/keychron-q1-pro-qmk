# Keychron Q1 Pro

## Build and flash

Back up your VIA layout, macros, knob assignments and previous firmware.
Follow the [build and verification instructions](../../../AGENTS.md#build-and-verify)
with the target below. Choose `via` for remapping or `default` for the stock layout.

| Layout | Target | USB product ID | VIA definition |
| --- | --- | --- | --- |
| ANSI | `ansi_knob` | `0x0610` | [ANSI](via_json/q1_pro_ansi_knob.json) |
| ISO | `iso_knob` | `0x0611` | [ISO](via_json/q1_pro_iso_knob.json) |
| JIS | `jis_encoder` | `0xA612` | No JIS JSON included |

Connect USB, switch to **Off**, hold the reset button under the space bar and
switch to **Cable**. Release reset when STM32 DFU appears. Flash the matching
Q1 Pro binary with QMK Toolbox and keep USB connected until it finishes.
To roll back, repeat with the previous binary and restore your VIA backup.

## Bluetooth and battery

- Tap **Fn + 1 / 2 / 3** to switch hosts. Hold for over two seconds to pair
  a new device in that slot. Press a key to wake the board after switching modes.
- Press **Fn + B** to check the battery on the keyboard without an app.
- Keep the switch on **Bluetooth** for fresh readings, including while charging.
  Cable mode can show an old reading or none at all.

## Battery reporting on macOS

Both keymaps use the [battery protocol](battery_report.c) adapted from
[bkovacev/keychron-macos](https://github.com/bkovacev/keychron-macos/tree/219e5a1bc7296bcc79fb4d36f30bc001c7cf0ec3).
Only the companion app is needed from that project. Use this fork's Q1 Pro
firmware and leave the CKBT51 module unchanged.

Open **Keychron Q1 Pro**, grant **System Settings → Privacy & Security →
Input Monitoring**, then restart the app. Connect over Bluetooth, type a few
keys and pause. Check the menu bar or use Refresh. The app also publishes
the level to macOS Batteries (`pmset -g accps`). The charging icon indicates
USB power. App lighting controls are unsupported.

<details>
<summary>Build the app with the Q1 Pro display name (macOS 13+, Swift 5.9+)</summary>

Run in a separate checkout. Quit the app before replacing an existing copy
and recheck Input Monitoring after rebuilding.

```sh
git clone https://github.com/bkovacev/keychron-macos.git
cd keychron-macos
git checkout 219e5a1bc7296bcc79fb4d36f30bc001c7cf0ec3
cd macos
sed -i '' 's/Keychron K10 Pro/Keychron Q1 Pro/g' Sources/K10ProBattery/*.swift
sed -E -i '' '/CFBundle(Name|DisplayName)/s|<string>.*</string>|<string>Keychron Q1 Pro</string>|' Makefile
make app
ditto K10ProBattery.app "$HOME/Applications/Keychron Q1 Pro.app"
open "$HOME/Applications/Keychron Q1 Pro.app"
```

</details>

## VIA

Raw matrix polling is disabled. Check custom keycodes before importing a layout.

| Function | VIA keycodes |
| --- | --- |
| Task View through Siri | `0x7E06–0x7E0A` |
| Bluetooth hosts 1–3 | `0x7E0B–0x7E0D` |
| Battery level | `0x7E0E` |
