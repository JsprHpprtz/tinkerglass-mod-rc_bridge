// SPDX-License-Identifier: AGPL-3.0-or-later
#include <assert.h>
#include <fcntl.h>
#include <linux/input.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "input.h"

static int active = -1;
static int scenario;

int __wrap_open(const char *path, int flags, ...) {
    assert((flags & O_ACCMODE) == O_RDONLY);
    assert(active == -1);
    if (strcmp(path, "/dev/input/event7")) return -1;
    return active = 100;
}

int __wrap_close(int fd) {
    assert(fd == active);
    active = -1;
    return 0;
}

int __wrap_ioctl(int fd, unsigned long req, ...) {
    assert(fd == active);
    va_list args;
    va_start(args, req);
    void *p = va_arg(args, void *);
    va_end(args);
    assert(_IOC_TYPE(req) == 'E' && _IOC_DIR(req) == _IOC_READ);
    unsigned nr = _IOC_NR(req);
    if (nr == _IOC_NR(EVIOCGID))
        ((struct input_id *)p)->bustype = scenario == 0 ? BUS_BLUETOOTH : BUS_USB;
    else if (nr == _IOC_NR(EVIOCGBIT(0, 0)))
        *(unsigned long *)p = 1UL << EV_ABS;
    else if (nr == _IOC_NR(EVIOCGBIT(EV_ABS, 0)))
        *(unsigned long *)p = 15;
    else if (nr >= _IOC_NR(EVIOCGABS(0)) && nr <= _IOC_NR(EVIOCGABS(3)))
        ((struct input_absinfo *)p)->maximum = scenario == 1 && nr == _IOC_NR(EVIOCGABS(3)) ? 0 : 1023;
    else return -1;
    return 0;
}

int main(void) {
    rc_usb_device dev;
    for (scenario = 0; scenario < 3; ++scenario) {
        assert(rc_usb_discover(&dev, 1) == (scenario == 2));
        assert(active == -1);
    }
    assert(dev.axes == 4 && dev.buttons == 0);
    assert(!strcmp(dev.path, "/dev/input/event7"));
    puts("USB discovery tests passed");
}
