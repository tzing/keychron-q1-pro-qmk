include keyboards/keychron/common/keychron_common.mk
include keyboards/keychron/common/wireless/bluetooth.mk

# Link the board's HC595 scanner instead of QMK's weak matrix hooks.
SRC += keyboards/keychron/q1_pro/matrix.c

SRC += keyboards/keychron/q1_pro/battery_report.c

# Keep VIA matrix polling disabled on this board.
OPT_DEFS += -UVIA_INSECURE
