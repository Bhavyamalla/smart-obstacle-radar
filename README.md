# Smart Obstacle-Detection Radar with GPS-Tagged SMS Alerts

An Arduino-based radar system that sweeps a servo-mounted ultrasonic sensor
across 15°–165°, detects obstacles in real time, and — when an obstacle is
found within range — fetches the current GPS location and sends an SMS
alert with coordinates via GSM.

## Features
- Continuous 15°–165° servo sweep with live distance sensing (HC-SR04 via NewPing)
- 16x2 I2C LCD showing live angle + distance readout
- Obstacle threshold detection (<30 cm)
- GPS location fix (NEO-6M) on obstacle detection
- Automatic SMS alert with distance + coordinates via GSM (SIM900A)
- Serial output of angle/distance pairs for external visualization

## Hardware Used
- Arduino Uno (or compatible)
- HC-SR04 Ultrasonic Sensor
- SG90 (or similar) Servo Motor
- 16x2 LCD with I2C backpack (address 0x27)
- SIM900A GSM Module
- NEO-6M GPS Module

## Pin Mapping
| Component        | Pin(s)     |
|-------------------|-----------|
| Ultrasonic Trig   | D10       |
| Ultrasonic Echo   | D11       |
| Servo Signal      | D12       |
| GSM RX/TX         | D7 / D8   |
| GPS RX/TX         | D4 / D5   |
| LCD (I2C)         | SDA / SCL |

## Libraries Required
Install via Arduino IDE Library Manager:
- `Servo`
- `Wire`
- `LiquidCrystal_I2C`
- `NewPing`
- `SoftwareSerial`

## Setup
1. Wire the components as per the pin mapping above
2. Open `firmware/smart_radar/smart_radar.ino` in Arduino IDE
3. Replace the placeholder number in `sendSMS()` with your target number
4. Upload to your Arduino
5. Open Serial Monitor at 9600 baud to view the angle/distance stream

## Known Limitations
- Uses two `SoftwareSerial` instances (GSM + GPS); only one can actively
  receive at a time on most AVR boards, which is a known constraint if both
  modules need to listen simultaneously.
- GPS fix requires clear sky visibility and may take time to lock indoors.

## License
No license currently applied — all rights reserved by default.