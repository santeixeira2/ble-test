#!/bin/bash

# Helper script to fix serial port issues on macOS

echo "Checking for processes using Arduino serial ports..."
echo ""

# Find all Arduino-related ports
PORTS=$(arduino-cli board list 2>/dev/null | grep -E "arduino|USB|ACM" | awk '{print $1}')

if [ -z "$PORTS" ]; then
    echo "No Arduino boards detected."
    exit 1
fi

for PORT in $PORTS; do
    echo "Checking port: $PORT"
    
    # Check if port exists
    if [ -e "$PORT" ]; then
        # Find processes using the port
        PROCESSES=$(lsof "$PORT" 2>/dev/null | grep -v COMMAND)
        
        if [ -n "$PROCESSES" ]; then
            echo "  Processes using $PORT:"
            echo "$PROCESSES" | while read line; do
                echo "    $line"
                PID=$(echo "$line" | awk '{print $2}')
                if [ -n "$PID" ] && [ "$PID" != "PID" ]; then
                    echo "    → Killing process $PID..."
                    kill -9 "$PID" 2>/dev/null && echo "    ✓ Killed" || echo "    ✗ Failed to kill"
                fi
            done
        else
            echo "  ✓ Port is free"
        fi
        
        # Check permissions
        if [ ! -r "$PORT" ] || [ ! -w "$PORT" ]; then
            echo "  ⚠ Permission issue detected"
            echo "  Try: sudo chmod 666 $PORT"
        fi
    else
        echo "  ✗ Port not found"
    fi
    echo ""
done

echo "Done! Try running ./build.sh again."

