# Keychron Q1 Pro

Maintain this personal fork for daily use. Preserve existing settings and behavior.
The initial 2025q3 port is a hardware test baseline. Keep new features and unrelated
QMK backports separate until the owner has tested the board.

## Branches and remotes

Check `git status -sb` and `git branch -avv` before starting.
- `main` starts at Keychron's `2025q3` and tracks `origin/main`.
- Keep `2025q3` and `wls_2025q1` as exact, fast-forward-only mirrors of their
  same-named upstream branches. Inspect any divergence before proceeding.
- Push personal work only to `origin` (tzing/keychron-q1-pro-qmk).
  Treat `upstream` (Keychron/qmk_firmware) and `qmk` (qmk/qmk_firmware) as read-only.

## Upstream updates

Fetch upstream and origin. Keep mirror updates separate from integration.
On main, review `git log --oneline HEAD..upstream/2025q3`, including changes to
Keychron common code, wireless, STM32L432, ChibiOS and EEPROM layout.
Check for equivalent fixes before applying a backport.

## Q1 Pro development

Start in `keyboards/keychron/q1_pro/`. Check the layout and keymap before editing.
Prefer board-local adaptations of the native Keychron common and wireless code.
Keep Q1 Pro pin assignments, matrix scanning, power behavior and CKBT51 support.
Keep VIA matrix polling disabled. Check custom keycode order against VIA JSON.
Isolate necessary shared changes and check for effects on other keyboards.
Put personal behavior in keymaps when possible.

## Local build environment

Keep toolchain versions unpinned. Use compatible versions available locally.
The verified setup runs natively on Apple Silicon macOS and cross-compiles for the STM32L432.

- Install the QMK CLI and Python dependencies with `uv tool install --with-requirements requirements.txt qmk` from the repository root.
- On macOS, install the USB libraries and DFU tools with `brew install hidapi libusb dfu-util`.
- Use the Arm GNU Toolchain for the `arm-none-eabi` target, including Newlib and binutils.
  On this Mac, `~/.local/bin` exposes both `qmk` and the Arm tools.

From the repository root, initialize the four required submodules at the revisions
recorded by Git. Repeat after switching to a revision that changes them.

```sh
git submodule update --init --depth 1 -- lib/chibios lib/chibios-contrib lib/lufa lib/printf
```

## Build and verify

For shared firmware changes, build both keymaps from the repository root.
These commands were verified for ANSI with a knob. Substitute the target layout when needed.

```sh
make -j6 SKIP_GIT=yes keychron/q1_pro/ansi_knob:default
make -j6 SKIP_GIT=yes keychron/q1_pro/ansi_knob:via
dfu-suffix -c keychron_q1_pro_ansi_knob_default.bin
dfu-suffix -c keychron_q1_pro_ansi_knob_via.bin
```

Check each ELF for the board's matrix hooks before flashing. QMK's weak
fallbacks can enumerate over USB and answer VIA without scanning any keys.

```sh
for elf in .build/keychron_q1_pro_ansi_knob_{default,via}.elf; do
    arm-none-eabi-nm "$elf" | awk '$2 == "T" && $3 ~ /^(matrix_init_custom|matrix_scan_custom|select_all_cols)$/ {print; n++} END {exit n != 3}' || exit 1
done
```

`SKIP_GIT=yes` skips automatic downloads of unrelated submodules and sets embedded
Git version fields to `NA`. Omit it when the firmware needs Git metadata.
The `.bin` files appear in the repository root. Report build and DFU suffix results
separately from hardware checks such as Bluetooth reconnection, sleep and wake,
VIA setting persistence, RGB lighting, layer switching, and knob actions.
