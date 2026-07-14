"""
serial_bridge.py

Reads JSON sensor readings printed by the Arduino over Serial,
and forwards each reading to your Flask server via HTTP POST.

Setup:
    pip install pyserial requests

Usage:
    python serial_bridge.py
"""

import json
import time

import requests # type: ignore
import serial # type: ignore

# ---- CONFIG: update these two values ----
SERIAL_PORT = "COM4"          # match the port shown in Arduino IDE / Device Manager
BAUD_RATE = 115200            # must match Serial.begin() in the Arduino sketch
SERVER_URL = "http://127.0.0.1:5000/api/readings"# -------------------------------------------

def main():
    print(f"Connecting to {SERIAL_PORT} at {BAUD_RATE} baud...")
    ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=2)
    time.sleep(2)  # give the Arduino time to reset after the serial connection opens
    print("Connected. Listening for sensor data...\n")

    while True:
        try:
            line = ser.readline().decode("utf-8", errors="ignore").strip()

            if not line:
                continue

            print(f"Raw line: {line}")

            # Only try to parse lines that look like JSON
            if not line.startswith("{"):
                continue

            data = json.loads(line)

            response = requests.post(SERVER_URL, json=data, timeout=5)
            print(f"  -> Sent to Flask. Status: {response.status_code}, Response: {response.text}")

        except json.JSONDecodeError:
            print("  -> Skipped: not valid JSON")
        except requests.exceptions.RequestException as e:
            print(f"  -> Failed to reach Flask server: {e}")
        except KeyboardInterrupt:
            print("\nStopping bridge...")
            break
        except Exception as e:
            print(f"  -> Unexpected error: {e}")

    ser.close()


if __name__ == "__main__":
    main()