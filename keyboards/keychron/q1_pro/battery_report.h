// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <stdbool.h>
#include <stdint.h>

void battery_report_notify_sample(void);
bool battery_report_prepare_reply(uint8_t *data, uint8_t length);
