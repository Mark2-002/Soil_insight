# Soil Insight

A Zephyr RTOS application that reads measurements from an ADS1115 I²C ADC and reports them through the device console. The firmware sequences GPIO outputs and prints averaged ADC and voltage readings.

## Hardware

- Zephyr-supported board with an accessible `gpio0` and `i2c0` device
- ADS1115 ADC at I²C address `0x48`
- GPIO pins 22–29 used for output sequencing (pins 26 and 27 are skipped)

The I²C bus is configured for standard mode (100 kHz) in `app.overlay`.

## How It Works

1. The application configures `i2c0` and looks up the ADS1115 through the `mysensor` device-tree node.
2. For each enabled GPIO pin from 22 through 29, it:
   - Sets the GPIO pin high.
   - Configures the ADS1115 for continuous conversion at approximately 8 samples per second with a ±0.512 V input range.
   - Takes 10 ADC readings and calculates their average.
   - Converts the averaged value to voltage and prints the result.
   - Sets the GPIO pin low.
3. The measured voltage data is converted into digit groups and printed as `PktData`.

## Project Structure

```text
.
├── CMakeLists.txt
├── app.overlay
├── prj.conf
└── src
    └── main.c
```

## Requirements

- [Zephyr RTOS](https://docs.zephyrproject.org/) development environment
- CMake 3.20 or newer
- A configured Zephyr board target
- I²C and GPIO support in the selected board
- An ADS1115 connected to I²C bus 0 at address `0x48`

## Build

Set your Zephyr environment and run:

```bash
west build -b <your-board> .
```

Or, with an existing Zephyr workspace, use:

```bash
cmake -S . -B build -DBOARD=<your-board>
cmake --build build
```

The exact board name and build command depend on your Zephyr setup.

## Flash

After building, flash the application using the Zephyr runner for your board:

```bash
west flash
```

## Configuration

`app.overlay` enables `i2c0`, sets it to 100 kHz, and declares the ADS1115 as `mysensor` at address `0x48`.

`prj.conf` enables:

- GPIO
- I²C
- Floating-point support

`src/main.c` can be adjusted for:

- GPIO pin selection
- ADS1115 I²C address
- ADC configuration
- Number of samples
- Measurement output format

## Example Output

```text
Led 22 is ON
ADC Value: 1234, Voltage: 0.154 V
Led 22 is OFF

PktData:- 154  ...
```

Actual values will vary based on the board, ADC readings, connected sensor, and GPIO configuration.

## License

No license has been specified for this repository.
