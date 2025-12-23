# ATtiny25 Christmas Tree LED Badge

A miniature Christmas tree LED decoration powered by an ATtiny25/45/85 microcontroller and a CR2032 coin cell battery. Features 12+ white LEDs controlled via charlieplexing for maximum efficiency.

![Christmas Tree PCB](board.png)

### Demo Video

https://github.com/user-attachments/assets/video.mp4

## Features

- **Ultra-low power consumption**: Perfect for CR2032 battery operation
- **Charlieplexing**: Controls 12+ LEDs with only 4 I/O pins
- **Random twinkling patterns**: LEDs light up with varying delays for a natural effect
- **Compact design**: Small PCB form factor shaped like a Christmas tree
- **Supports ATtiny25/45/85**: Compatible with different flash sizes

## Hardware

### Components
- ATtiny25/45/85 microcontroller (SOIC-8 package)
- CR2032 coin cell battery holder
- 12+ white LEDs (charlieplexed configuration)
- Current limiting resistors
- Optional: ISP programming header

### Schematic

![Schematic](schematics.png)

The design uses 4 GPIO pins (PB0, PB1, PB3, PB4) to drive 12 LEDs using charlieplexing technique. This allows controlling N×(N-1) LEDs with N pins.

### PCB Layout

The PCB is designed in the shape of a Christmas tree and includes mounting holes for attaching as an ornament or badge.

## Firmware

### Features
- Watchdog timer-based operation for ultra-low power
- Random LED twinkling patterns
- PWM-based LED dimming
- Sleep modes between LED updates

### Memory Usage
- **Program Memory**: 636 bytes (31.1% of ATtiny25)
- **Data Memory**: 6 bytes (4.7% of ATtiny25)

### Fuse Settings

![Fuse Settings](fuses.png)

**Critical Fuse Configuration for ATtiny25/45/85:**

```
Low Fuse:      0x84
High Fuse:     0xDE
Extended Fuse: 0xFF
```

**Fuse Breakdown:**

**Low Fuse (0x84):**
- Internal 128 kHz oscillator
- Startup time: 6 CK + 64ms
- Clock output disabled

**High Fuse (0xDE):**
- Brown-out detection disabled
- EEPROM preserved through chip erase
- Watchdog timer always on: NO
- Serial programming enabled
- Debug wire disabled
- Reset enabled

**Extended Fuse (0xFF):**
- Self-programming disabled

### Programming

Using AVR ISP programmer:

```bash
# Set fuses (do this once)
avrdude -c usbasp -p attiny25 -U lfuse:w:0x84:m -U hfuse:w:0xde:m -U efuse:w:0xff:m

# Flash firmware
avrdude -c usbasp -p attiny25 -U flash:w:tiny25-xmas-tree.hex:i
```

Replace `attiny25` with `attiny45` or `attiny85` depending on your chip.

## Building

### Requirements
- Atmel Studio 7 or Microchip Studio
- AVR-GCC toolchain
- AVR ISP programmer (USBasp, Arduino as ISP, etc.)

### Compilation

1. Open `firmware/tiny25-xmas-tree.atsln` in Atmel Studio
2. Select Build → Build Solution (F7)
3. The compiled `.hex` file will be in `firmware/tiny25-xmas-tree/Debug/`

Alternatively, use the provided Makefile:

```bash
cd firmware/tiny25-xmas-tree/Debug
make -f Makefile
```

## Power Consumption

![Current Consumption](current-consumption.png)

The firmware uses aggressive power management:
- Watchdog timer interrupts (~16Hz) for timing
- Power-down sleep mode between LED updates
- Idle mode during LED PWM
- Estimated battery life: Several weeks to months depending on LED brightness

## How It Works

### Charlieplexing
With 4 pins, we can control up to 12 LEDs (4×3). Each LED is connected between two pins, with one pin as output HIGH and the other as output LOW. Unused pins are set to high-impedance (input mode) to prevent unwanted LED activation.

### LED Control
The firmware uses two lookup tables:
- `ledMask[]`: DDR register values to set pin directions
- `ledPlus[]`: PORT register values to set pin states

### Random Twinkling
A pseudo-random number generator creates natural-looking delays between LED activations, making the tree appear to twinkle.

## License

See [LICENSE](LICENSE) file for details.

## Assembly Tips

1. Program the ATtiny before soldering (requires ISP header)
2. Set fuses correctly to use internal 128KHz oscillator
3. Test LEDs before final assembly
4. Insert CR2032 battery last
5. Optional: Add a small switch to turn off the device

## Credits

Designed for the holiday season 2012/2013. Perfect as a gift, ornament, or wearable badge!

---

**Merry Christmas! 🎄**