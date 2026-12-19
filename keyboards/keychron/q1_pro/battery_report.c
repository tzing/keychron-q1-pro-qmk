/* Copyright 2026
 *
 * Battery reporting for Keychron K Pro / Q Pro (CKBT51) keyboards.
 * Adapted from bkovacev/keychron-macos, firmware/src/battery_report.c.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "keychron.h"
#include "battery_report.h"
#include "report_buffer.h"

// Use Keychron's queued Consumer path, including the normal inter-report delay.
extern void wireless_send_consumer(uint16_t data);

static bool     sampled;
static uint32_t sample_time;
static uint8_t  host_slot;

void battery_report_notify_sample(void) {
    sampled     = true;
    sample_time = timer_read32();
}

// K10ProBattery polls the USB interface when a cable is present, even in BT mode.
bool battery_report_prepare_reply(uint8_t *data, uint8_t length) {
    if (length != 32 || data[1] != 0x01) return false;

    uint16_t voltage = sampled ? battery_get_voltage() : 0;
    uint32_t age     = sampled ? timer_elapsed32(sample_time) / 1000 : 0;
    if (age > UINT16_MAX) age = UINT16_MAX;

    memset(data, 0, length);
    data[0]  = 0xAC;
    data[1]  = 0x81;
    data[2]  = 1; // Protocol version
    data[3]  = sampled ? battery_get_percentage() : UINT8_MAX;
    data[4]  = voltage;
    data[5]  = voltage >> 8;
    data[6]  = usb_power_connected() | (sampled << 1) | (battery_is_empty() << 2) | (battery_is_critical_low() << 3);
    data[7]  = get_transport();
    data[8]  = wireless_get_state();
    data[9]  = host_slot;
    data[10] = age;
    data[11] = age >> 8;

    uint16_t checksum = 0;
    for (uint8_t i = 1; i < length - 2; ++i) checksum += data[i];
    data[length - 2] = checksum;
    data[length - 1] = checksum >> 8;
    return true;
}

static uint16_t last_usage;
static uint32_t sent_at;
static bool     release_pending;
static bool     requested;
static enum { REQUEST_IDLE, REQUEST_SETTLING, REQUEST_HANDLED } request_state;
static uint32_t request_start;

void wireless_enter_connected_kb(uint8_t host_idx) {
    host_slot       = host_idx;
    sampled         = false; // Wait for an actual reading on this connection.
    last_usage      = 0;
    release_pending = false;
    requested       = false;
    request_state   = REQUEST_IDLE;
}

// Action 7 is a pulse on the Scroll Lock, Compose and Kana LED bits.
// Ignore other actions and partially assembled LED writes.
static void check_battery_request(void) {
    if ((host_keyboard_leds() & 0x1C) != 0x1C) {
        request_state = REQUEST_IDLE;
    } else if (request_state == REQUEST_IDLE) {
        request_start = timer_read32();
        request_state = REQUEST_SETTLING;
    } else if (request_state == REQUEST_SETTLING && timer_elapsed32(request_start) >= 50) {
        requested     = true;
        request_state = REQUEST_HANDLED;
    }
}

void wireless_post_task(void) {
    if (get_transport() != TRANSPORT_BLUETOOTH || wireless_get_state() != WT_CONNECTED) return;

    check_battery_request();
    if (release_pending) {
        // A real Consumer report supersedes the beacon. Never release a held media key.
        if (host_last_consumer_usage()) {
            release_pending = false;
        } else if (timer_elapsed32(sent_at) >= 20) {
            wireless_send_consumer(0);
            release_pending = false;
        }
        return;
    }

    if (!sampled || battery_is_critical_low() || host_last_consumer_usage()) return;
    uint32_t idle = last_input_activity_elapsed();
    if (idle < 400) return;
    if (!requested && (!last_input_activity_time() || idle >= 60000)) return;

    // K10ProBattery decodes the first 16-bit usage in CKBT51 report 0x0A.
    // Space automatic changes by one minute and refresh unchanged levels after five.
    uint16_t usage = (usb_power_connected() ? 0x0380 : 0x0300) + battery_get_percentage();
    if (!requested && last_usage && timer_elapsed32(sent_at) < (usage == last_usage ? 300000 : 60000)) return;

    for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
        if (matrix_get_row(row)) return;
    }
    if (!report_buffer_is_empty() || report_buffer_get_retry() || !report_buffer_next_inverval()) return;

    wireless_send_consumer(usage);
    last_usage      = usage;
    sent_at         = timer_read32();
    release_pending = true;
    requested       = false;
}
