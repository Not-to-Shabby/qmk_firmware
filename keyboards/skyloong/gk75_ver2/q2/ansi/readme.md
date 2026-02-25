# Skyloong GK75 ver2 Q2 ANSI

![GK75 ver2 Q2 ANSI](https://www.skyloong.vip)

A 75% keyboard with RGB matrix and rotary encoder, version 2.

* Keyboard Maintainer: [NaturalZh](https://github.com/NaturalZh)
* Hardware Supported: GK75 ver2 Q2 ANSI PCB
* Hardware Availability: [Skyloong](https://www.skyloong.vip)

Make example for this keyboard (after setting up your build environment):

    make skyloong/gk75_ver2/q2/ansi:default

For VIA + OpenRGB hybrid mode:

    make skyloong/gk75_ver2/q2/ansi:viahybrid

Flashing example for this keyboard:

    make skyloong/gk75_ver2/q2/ansi:default:flash

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).

## Bootloader

Enter the bootloader in 3 ways:

* **Bootmagic reset**: Hold down the key at (0,0) in the matrix (usually the top left key or Escape) and plug in the keyboard
* **Physical reset button**: Briefly press the button on the back of the PCB
* **Keycode in layout**: Press the key mapped to `QK_BOOT` if it is available
