// SPDX-License-Identifier: AGPL-3.0-or-later
#include <stdio.h>
#include "input.h"

#ifndef __linux__
#error "The USB probe requires Linux evdev"
#endif

int main(void) {
    rc_usb_device devices[RC_MAX_DEVICES];
    int count = rc_usb_discover(devices, RC_MAX_DEVICES);
    if (count <= 0) {
        fputs("No readable USB joystick with at least four usable axes found.\n", stderr);
        return 1;
    }
    for (int i = 0; i < count; ++i)
        printf("%s axes=%u buttons=%u\n", devices[i].path, devices[i].axes, devices[i].buttons);
    return 0;
}
