# OpenRGB Redragon K556 Devarajas Controller

A dedicated OpenRGB controller for the **Redragon K556 Devarajas** RGB mechanical keyboard (firmware v1.07, Sonix SN32F248B MCU).

## Why?

The Redragon K556 is detected by OpenRGB's generic EVision controller, but most lighting modes don't work correctly because the K556 firmware uses different mode IDs than the generic EVision mapping. This controller was built by probing the actual HID protocol on the K556 to determine the correct mode-to-byte mapping.

## Supported Modes

| Mode | Status |
|------|--------|
| Custom (per-key RGB) | Working |
| Static | Working |
| Breathing | Working |
| Color Wave | Working |
| Spectrum Cycle | Working |
| Reactive Ripple | Working |
| Reactive Line | Working |
| Starlight | Working |
| Starlight (Slow) | Working |
| Rainbow Vertical | Working |
| Hurricane | Working |
| Accumulate | Working |
| Visor | Working |
| Rainbow Circle | Working |

All modes support brightness control. Animated modes support speed control.

## Hardware Info

- **VID:PID:** `0x0C45:0x5004`
- **Manufacturer:** SONiX (Microdia)
- **MCU:** VS11K09A-1 (Sonix SN32F248B)
- **HID Interface:** 1
- **Usage Page:** `0xFF1C`

## Installation

### Prerequisites

```bash
# Ubuntu/Debian
sudo apt install build-essential qtcreator qt6-base-dev libhidapi-dev libusb-1.0-0-dev libmbedtls-dev git

# Fedora
sudo dnf install gcc-c++ qt6-qtbase-devel hidapi-devel libusb1-devel mbedtls-devel git

# Arch
sudo pacman -S base-devel qt6-base hidapi libusb mbedtls git
```

### Build and Install

1. Clone OpenRGB:

```bash
git clone https://gitlab.com/CalcProgrammer1/OpenRGB.git
cd OpenRGB
```

2. Clone this controller into the Controllers directory:

```bash
cd Controllers
git clone git@github.com:syndicalt/openrgb-reddragonk556-controller.git RedragonK556Controller
cd ..
```

3. Comment out the K556 entry in the EVision detector to prevent conflicts:

```bash
sed -i 's|^REGISTER_HID_DETECTOR_IP("EVision Keyboard 0C45:5004"|/*  REGISTER_HID_DETECTOR_IP("EVision Keyboard 0C45:5004"|; s|EVISION_KEYBOARD_USAGE_PAGE);|EVISION_KEYBOARD_USAGE_PAGE);  */|' Controllers/EVisionKeyboardController/EVisionKeyboardControllerDetect.cpp
```

4. Build and install:

```bash
qmake6 OpenRGB.pro
make -j$(nproc)
sudo make install
```

5. Set up udev rules (Linux):

```bash
sudo cp 60-openrgb.rules /etc/udev/rules.d/
sudo udevadm control --reload-rules
sudo udevadm trigger
```

### Verify

```bash
openrgb --list-devices
```

You should see:

```
0: Redragon K556 Devarajas
  Type:           Keyboard
  Description:    Redragon K556 Devarajas RGB Keyboard
  Modes: [Custom] Static Breathing 'Color Wave' 'Spectrum Cycle' ...
```

### Quick Test

```bash
# Static red
openrgb -d 0 -m "Static" -c FF0000

# Rainbow spectrum cycle
openrgb -d 0 -m "Spectrum Cycle"

# Breathing green
openrgb -d 0 -m "Breathing" -c 00FF00

# Color wave blue
openrgb -d 0 -m "Color Wave" -c 0000FF
```

## Technical Details

### Mode ID Mapping

The K556 firmware v1.07 uses different mode IDs than the generic EVision controller:

| Byte | K556 Effect | Generic EVision Effect |
|------|-------------|----------------------|
| 0x01 | Breathing | Color Wave (Short) |
| 0x02 | Color Wave | Color Wave (Long) |
| 0x03 | Breathing (dup) | Color Wheel |
| 0x04 | Broken | Spectrum Cycle |
| 0x05 | Breathing | Breathing |
| 0x06 | Static | Static |
| 0x07 | Nothing | Reactive |
| 0x08 | Reactive Ripple | Reactive Ripple |
| 0x09 | Reactive Line | Reactive Line |
| 0x0A | Starlight | Starlight (Fast) |
| 0x0B | **Spectrum Cycle** | Blooming |
| 0x0C | Rainbow Vertical | Rainbow Vertical |
| 0x0D | Hurricane | Hurricane |
| 0x0E | Accumulate | Accumulate |
| 0x0F | Starlight (Slow) | Starlight (Slow) |
| 0x10 | Visor | Visor |
| 0x11 | Broken (ignores color) | Surmount |
| 0x12 | Rainbow Circle | Rainbow Circle |
| 0x14 | Custom | Custom |

### Speed Scale

The K556 uses an inverted speed scale compared to OpenRGB's convention:
- Firmware: `0x00` = fastest, `0x0A` = slowest
- The controller inverts this so the OpenRGB speed slider works correctly (right = faster)

## License

GPL-2.0-or-later (same as OpenRGB)
