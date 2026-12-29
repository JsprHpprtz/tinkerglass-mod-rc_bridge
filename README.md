# N3 USB discovery only

**Do not install RC Bridge or flash any radio image on the Goggles N3.**
This branch is for a standalone Linux USB input check. The normal mod
build intentionally fails at rc_flash. No radio payload is listed for
packaging. Existing binaries, other branches and upstream releases are
unaffected. Use a clean build directory. Never reuse an earlier mod package.

## Evidence and limits

- TinkerGlass [PR #358](https://github.com/tinkerglass-org/tinkerglass/pull/358)
  reports installation and startup tests on one N3 running 01.00.1500.
  This does not validate the RC hardware, radio recovery or aircraft control.
- The upstream RC Bridge manifest lists Goggles 3 only. N3 USB host mode,
  RadioMaster detection on the goggles, Neo Manual mode, link loss and
  reliable recovery remain unverified. Keep the N3 on stock firmware.
- The Linux discovery tests cover simulated inputs only. They do not measure
  flight reliability. The probe never sends control data.

## Read-only USB joystick check

With a sibling tinkerglass checkout, run `bash tools/build_usb_probe.sh` on
Linux. Set `CC` to a matching cross-compiler for a different Linux target.
Run `./usb_probe` on the system hosting the controller, first unplugged and
then in USB Joystick mode. Look for a new event path and axis count.
Exit 1 means no matching readable device was found. Check USB host mode,
the cable, and input permissions. Discovery scans event0 through event31.

This uses the relay's USB discovery function without starting the relay or
linking the radio flasher. It does not check stick mapping, failsafe,
or aircraft compatibility. Goggles N3 hardware is untested. Do not flash
the Goggles 3 image on an N3.
