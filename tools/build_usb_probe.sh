#!/usr/bin/env bash
# SPDX-License-Identifier: AGPL-3.0-or-later
set -euo pipefail
cd "$(dirname "$0")/.."
tg=${TG_PLATFORM_DIR:-../tinkerglass}
"${CC:-cc}" -std=gnu11 -D_GNU_SOURCE -Os -ffunction-sections -fdata-sections \
    -Isrc/shared -I"$tg/device/runtime/common" -I"$tg/device/sdk" \
    tools/usb_probe.c src/shared/usb_input.c -Wl,--gc-sections -o "${1:-usb_probe}"
