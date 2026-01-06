# DHT11 Temperature and Humidity Sensor Project

This project uses Arduino CLI to build and upload a sketch that reads temperature and humidity data from a DHT11 sensor with a 2-second delay between readings.

## ⚠️ Important Note

**DHT11 measures Temperature and Humidity, NOT Pressure.** 
- For pressure measurements, you would need sensors like BMP280, BME280, or BME680.
- This project measures Temperature and Humidity as those are what DHT11 provides.

## Hardware Requirements

- ESP32 development board
- DHT11 Temperature and Humidity Sensor
- 10kΩ pull-up resistor (between DATA and VCC)
- Jumper wires

## Hardware Connections

```
DHT11 Sensor    ESP32
-----------     -------
VCC       ->    3.3V (or 5V if your ESP32 board has 5V pin)
GND       ->    GND
DATA      ->    GPIO Pin 2 (or any available GPIO pin)
```

**Important:** 
- Add a 10kΩ pull-up resistor between the DATA pin and VCC
- ESP32 uses 3.3V logic levels (most ESP32 boards have a 3.3V pin)
- Some ESP32 boards also have a 5V pin if your DHT11 module requires it

## Software Requirements

- Arduino CLI installed and configured
- DHT sensor library

## Setup Instructions

### 1. Install Arduino CLI

If you don't have Arduino CLI installed:

**macOS (using Homebrew):**
```bash
brew install arduino-cli
```

**Linux:**
```bash
curl -fsSL https://raw.githubusercontent.com/arduino/arduino-cli/master/install.sh | sh
```

**Windows:**
Download from: https://github.com/arduino/arduino-cli/releases

### 2. Initialize Arduino CLI

```bash
arduino-cli config init
```

### 3. Update Core Index

```bash
arduino-cli core update-index
```

### 4. Install ESP32 Board Package

```bash
arduino-cli core update-index
arduino-cli core install esp32:esp32
```

### 5. Install Required Libraries

```bash
arduino-cli lib install "DHT sensor library"
arduino-cli lib install "Adafruit Unified Sensor"
```

### 6. Verify Your Board Connection

List available ports:
```bash
arduino-cli board list
```

Update the `arduino-cli.yaml` file with your correct port and board FQBN if different from the default ESP32.

## Building and Uploading

### Option 1: Using the Build Script

```bash
chmod +x build.sh
./build.sh
```

### Option 2: Manual Commands

**Compile the sketch:**
```bash
arduino-cli compile --fqbn esp32:esp32:esp32 .
```

**Upload to board:**
```bash
arduino-cli upload -p /dev/cu.usbserial-0001 --fqbn esp32:esp32:esp32 .
```

Replace `/dev/cu.usbserial-0001` with your actual port (check with `arduino-cli board list`).

Note: Arduino CLI expects the sketch directory (`.` for current directory). The sketch file must be named `BLETemperature.ino` to match the directory name.

**ESP32 Upload Tips:**
- If upload fails, try holding the BOOT button while uploading
- Some ESP32 boards require pressing RESET after upload
- Common ESP32 ports on macOS: `/dev/cu.usbserial-*`, `/dev/cu.SLAB_USBtoUART`

### Option 3: Using Arduino CLI with Config File

```bash
arduino-cli compile --config-file arduino-cli.yaml .
arduino-cli upload --config-file arduino-cli.yaml .
```

## Viewing Serial Output

After uploading, open the Serial Monitor to view the sensor readings:

```bash
arduino-cli monitor -p /dev/cu.usbserial-0001 -c baudrate=115200
```

Or use the Arduino IDE Serial Monitor (Tools → Serial Monitor) set to 115200 baud.

## Expected Output

The Serial Monitor will display readings every 2 seconds:

```
DHT11 Temperature and Humidity Sensor
=====================================
Sensor initialized. Starting readings...

--- Sensor Reading ---
Humidity: 45.00 %
Temperature: 23.50 °C | 74.30 °F
Heat Index: 23.20 °C | 73.76 °F

--- Sensor Reading ---
Humidity: 45.20 %
Temperature: 23.60 °C | 74.48 °F
Heat Index: 23.30 °C | 73.94 °F
```

## Troubleshooting

### "Failed to read from DHT sensor!"
- Check wiring connections
- Verify the pull-up resistor is connected
- Ensure the sensor is powered (VCC connected)
- Try a different digital pin (update `DHTPIN` in the code)

### "Port not found"
- Run `arduino-cli board list` to see available ports
- Update the port in `arduino-cli.yaml` or use `-p` flag

### Library not found
- Ensure libraries are installed: `arduino-cli lib list`
- Reinstall if needed: `arduino-cli lib install "DHT sensor library"`

### ESP32 Upload Issues (stk500_getsync errors)
- **Hold BOOT button:** Press and hold the BOOT button on your ESP32 board, then start the upload. Release BOOT when upload begins
- **Press RESET:** Some ESP32 boards need RESET pressed after upload
- **Check drivers:** Ensure USB-to-Serial drivers are installed (CP2102, CH340, or FTDI drivers)
- **Try different port:** Some ESP32 boards appear as `/dev/cu.SLAB_USBtoUART` instead of `/dev/cu.usbserial-*`
- **Manual upload mode:** Some ESP32 boards require entering download mode manually:
  1. Hold BOOT button
  2. Press and release RESET button
  3. Release BOOT button
  4. Start upload immediately

## Customization

- **Change delay:** Modify `DELAY_MS` constant (currently 2000ms = 2 seconds)
- **Change pin:** Modify `DHTPIN` define (currently pin 2)
- **Different board:** Update FQBN in `arduino-cli.yaml`

## Adding Pressure Sensor

If you need pressure measurements, consider adding:
- **BMP280** - Temperature and Pressure
- **BME280** - Temperature, Humidity, and Pressure
- **BME680** - Temperature, Humidity, Pressure, and Gas

These sensors use I2C or SPI communication and require different libraries.

