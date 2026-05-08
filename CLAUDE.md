# Microcontrollers Project

## Working Rules

- Always check things directly (serial port, device files, compile output) rather than asking the user to verify. Use `ls /dev/ttyACM*`, `stty` + `cat`, or serial output to diagnose issues autonomously.

## Hardware

- Arduino Uno (first generation), connected via USB to Windows desktop
- Development environment: WSL2 (distro: Ubuntu)

## arduino-cli

Installed in WSL. Core and libraries:
- Core: `arduino:avr` (for Arduino Uno)
- Libraries: `LiquidCrystal I2C`, `Wire` (bundled with core)

### Common commands

```bash
# Compile
arduino-cli compile --fqbn arduino:avr:uno <sketch_dir>/

# Upload
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno <sketch_dir>/

# Compile and upload in one step
arduino-cli compile --fqbn arduino:avr:uno <sketch_dir>/ && \
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno <sketch_dir>/

# Monitor serial output (Ctrl+C to exit)
arduino-cli monitor -p /dev/ttyACM0

# Install a library
arduino-cli lib install "<Library Name>"
```

## WSL USB Setup (Arduino via usbipd-win)

WSL2 doesn't have native USB access. Use `usbipd-win` to bridge the Arduino.

### One-time setup

1. Install usbipd-win on Windows (PowerShell as Admin):
   ```powershell
   winget install usbipd
   ```

2. Add user to `dialout` group in WSL (already done):
   ```bash
   sudo usermod -aG dialout $USER
   ```

### Every session (when Arduino is plugged in)

1. Find the Arduino bus ID (PowerShell as Admin):
   ```powershell
   usbipd list
   ```

2. Attach it to WSL (replace `1-8` with the current BUSID):
   ```powershell
   usbipd attach --wsl --busid 1-8
   ```

3. Verify in WSL — should show `/dev/ttyACM0`:
   ```bash
   ls /dev/ttyACM*
   ```

### Notes

- Must re-attach after every unplug/replug or WSL restart
- Genuine Arduino Uno → `/dev/ttyACM0`
- Clone Arduino Uno (CH340 chip) → `/dev/ttyUSB0`
- `usbipd attach` requires Windows PowerShell as Administrator
