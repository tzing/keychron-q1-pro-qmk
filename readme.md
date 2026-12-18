# Keychron Q1 Pro — Personal QMK Fork

> [!WARNING]
> **This unofficial fork is experimental and may be unstable.** For everyday use, start with [Keychron’s official QMK repository](https://github.com/Keychron/qmk_firmware).

I use this fork to develop and maintain custom keymaps and features for my own Q1 Pro. Changes reflect how I use my keyboard and may not suit other setups.

## Q1 Pro on Keychron 2025q3

This fork uses Keychron's `2025q3` firmware and shared CKBT51 Bluetooth stack
with the Q1 Pro matrix, layouts and keymaps.

Build from the repository root after following the [toolchain setup](AGENTS.md#local-build-environment).

```sh
make -j6 SKIP_GIT=yes keychron/q1_pro/ansi_knob:via
dfu-suffix -c keychron_q1_pro_ansi_knob_via.bin
```

Use `default` for the static keymap. Select the exact layout printed on your
board or identified by its keys. The build targets are `ansi_knob`, `iso_knob`
and `jis_encoder`. See the [board notes](keyboards/keychron/q1_pro/readme.md)
for the test procedure and rollback instructions.

**Before flashing**, save your VIA layout, record macros and knob assignments,
and keep a working firmware image for your layout.
