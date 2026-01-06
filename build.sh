#!/bin/bash

# Build and Upload Script for DHT11 Temperature Sensor Project
# This script compiles and uploads the Arduino sketch

set -e  # Exit on error

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Configuration
SKETCH_DIR="."  # Current directory (Arduino CLI expects directory, not file)
FQBN="esp32:esp32:esp32"  # ESP32 board

echo -e "${GREEN}DHT11 Temperature Sensor - Build Script${NC}"
echo "=========================================="
echo ""

# Check if Arduino CLI is installed
if ! command -v arduino-cli &> /dev/null; then
    echo -e "${RED}Error: Arduino CLI is not installed!${NC}"
    echo "Install it with: brew install arduino-cli (macOS)"
    echo "Or visit: https://github.com/arduino/arduino-cli"
    exit 1
fi

echo -e "${YELLOW}Step 1: Checking Arduino CLI version...${NC}"
arduino-cli version
echo ""

# Detect port automatically
echo -e "${YELLOW}Step 2: Detecting connected boards...${NC}"
BOARD_LIST=$(arduino-cli board list)
echo "$BOARD_LIST"
echo ""

PORT=$(echo "$BOARD_LIST" | grep -E "esp32|ESP32|USB|ACM|SLAB" | head -1 | awk '{print $1}')

if [ -z "$PORT" ]; then
    echo -e "${RED}Error: No Arduino board detected!${NC}"
    echo "Please connect your Arduino board and try again."
    exit 1
fi

echo -e "${GREEN}Found board on port: $PORT${NC}"

# Check if port is accessible and try to close any processes using it
if [ -e "$PORT" ]; then
    echo -e "${YELLOW}Checking port accessibility...${NC}"
    # Try to close any processes using the port (like Serial Monitor)
    lsof -ti "$PORT" 2>/dev/null | xargs kill -9 2>/dev/null || true
    sleep 1
else
    echo -e "${YELLOW}Warning: Port $PORT not found. Trying alternative port...${NC}"
    # Try tty version if cu doesn't work
    TTY_PORT=$(echo "$PORT" | sed 's/cu\./tty./')
    if [ -e "$TTY_PORT" ]; then
        echo -e "${YELLOW}Using alternative port: $TTY_PORT${NC}"
        PORT="$TTY_PORT"
    fi
fi
echo ""

# Check if ESP32 board package is installed
echo -e "${YELLOW}Step 3: Checking ESP32 board package...${NC}"
if ! arduino-cli core list | grep -q "esp32:esp32"; then
    echo -e "${YELLOW}Installing ESP32 board package...${NC}"
    arduino-cli core update-index
    arduino-cli core install esp32:esp32
    echo ""
fi

# Verify libraries are installed
echo -e "${YELLOW}Step 4: Checking required libraries...${NC}"
if ! arduino-cli lib list | grep -q "DHT sensor library"; then
    echo -e "${YELLOW}Installing DHT sensor library...${NC}"
    arduino-cli lib install "DHT sensor library"
fi

if ! arduino-cli lib list | grep -q "Adafruit Unified Sensor"; then
    echo -e "${YELLOW}Installing Adafruit Unified Sensor library...${NC}"
    arduino-cli lib install "Adafruit Unified Sensor"
fi
echo ""

# Compile
echo -e "${YELLOW}Step 5: Compiling sketch...${NC}"
if arduino-cli compile --fqbn $FQBN $SKETCH_DIR; then
    echo -e "${GREEN}✓ Compilation successful!${NC}"
else
    echo -e "${RED}✗ Compilation failed!${NC}"
    exit 1
fi
echo ""

# Ask for confirmation before uploading
read -p "Upload to board? (y/n) " -n 1 -r
echo ""
if [[ ! $REPLY =~ ^[Yy]$ ]]; then
    echo "Upload cancelled."
    exit 0
fi

# Upload
echo -e "${YELLOW}Step 6: Uploading to board...${NC}"
echo -e "${YELLOW}Make sure no Serial Monitor or other program is using the port.${NC}"
echo ""

# Small delay to ensure port is ready
sleep 1

# Try upload with verbose output for debugging
if arduino-cli upload -p $PORT --fqbn $FQBN $SKETCH_DIR --verbose; then
    echo -e "${GREEN}✓ Upload successful!${NC}"
    echo ""
    echo -e "${GREEN}Setup complete!${NC}"
    echo ""
    echo "To view sensor readings, open Serial Monitor:"
    echo "  arduino-cli monitor -p $PORT -c baudrate=115200"
    echo ""
    echo "Or use Arduino IDE Serial Monitor (Tools → Serial Monitor, 115200 baud)"
else
    echo -e "${RED}✗ Upload failed!${NC}"
    echo ""
    echo -e "${YELLOW}Troubleshooting tips:${NC}"
    echo "1. Make sure no Serial Monitor is open (close Arduino IDE Serial Monitor)"
    echo "2. Try unplugging and replugging the USB cable"
    echo "3. Press the reset button on your Arduino board"
    echo "4. Check if another program is using the port:"
    echo "   lsof $PORT"
    echo "5. Try manually uploading:"
    echo "   arduino-cli upload -p $PORT --fqbn $FQBN ."
    exit 1
fi

