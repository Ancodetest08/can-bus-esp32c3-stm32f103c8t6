# CAN Bus Communication System - ESP32-C3 & STM32F103C8T6

A complete CAN Bus communication system with ESP32-C3 as transmitter and STM32F103C8T6 as receiver, using MCP2515 CAN controller modules.

## 1. Overview

This project demonstrates bidirectional CAN Bus communication:
- **ESP32-C3**: Transmitter - Sends CAN frames with specific data
- **STM32F103C8T6**: Receiver - Receives CAN frames and displays data on OLED screen

## 2. Hardware Requirements

### Transmitter (ESP32-C3)
- ESP32-C3 Development Board (or ESP32-C3 SuperMini)
- MCP2515 CAN Bus Module (8MHz crystal)
- CAN Transceiver (typically integrated)

### Receiver (STM32F103C8T6)
- STM32F103C8T6 (Blue Pill) Development Board
- MCP2515 CAN Bus Module (8MHz crystal)
- SSD1306 OLED Display (128x64, I2C)
- CAN Transceiver (typically integrated)

## 3. Wiring Diagrams

### ESP32-C3 Transmitter
| ESP32-C3 Pin | MCP2515 Pin | Function    |
|--------------|-------------|-------------|
| GPIO 6       | SCK         | SPI Clock   |
| GPIO 7       | MOSI        | SPI MOSI    |
| GPIO 2       | MISO        | SPI MISO    |
| GPIO 10      | CS          | Chip Select |
| 3.3V         | VCC         | Power       |
| GND          | GND         | Ground      |

### STM32F103C8T6 Receiver
**MCP2515 Connection:**
| STM32F103C8T6 Pin | MCP2515 Pin | Function    |
|-------------------|-------------|-------------|
| PA5               | SCK         | SPI Clock   |
| PA7               | MOSI        | SPI MOSI    |
| PA6               | MISO        | SPI MISO    |
| PA4               | CS          | Chip Select |
| 3.3V              | VCC         | Power       |
| GND               | GND         | Ground      |

**SSD1306 OLED Connection:**
| STM32F103C8T6 Pin | OLED Pin | Function |
|-------------------|----------|----------|
| PB6               | SCL      | I2C Clock|
| PB7               | SDA      | I2C Data |
| 3.3V              | VCC      | Power    |
| GND               | GND      | Ground   |

### CAN Bus Connection
Connect the two MCP2515 modules together:
```
MCP2515 (ESP32C3) CAN_H ──────── CAN_H MCP2515 (STM32F103C8T6)
MCP2515 (ESP32C3) CAN_L ──────── CAN_L MCP2515 (STM32F103C8T6)
                  120Ω           120Ω
                Terminator      Terminator
```

## 4. Required Libraries

- [autowp/arduino-mcp2515](https://github.com/autowp/arduino-mcp2515)
- [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library)
- [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306)

Install via Arduino Library Manager or PlatformIO:
```bash
pio lib install "autowp/arduino-mcp2515"
pio lib install "adafruit/Adafruit GFX Library"
pio lib install "adafruit/Adafruit SSD1306"
```

## 5. Configuration

- **CAN Speed**: 125 KBPS
- **MCP2515 Crystal**: 8 MHz
- **Serial Baud Rate**: 115200
- **OLED I2C Address**: 0x3C

## 6. CAN Frame Structure

### Transmitted Frame (ESP32-C3)
- **CAN ID**: 0x036 (54 decimal)
- **Data Length**: 8 bytes
- **Data[0]**: 0x8E (142 decimal)
- **Data[1]**: 0x87 (135 decimal)
- **Data[2-7]**: 0x00

### Received Frame (STM32F103C8T6)
The receiver counts successful receptions when:
- Data[0] = 142 AND Data[1] = 135

## 7. Installation and Usage

### 1. Clone Repository
```bash
git clone https://github.com/ancodetest08/can-bus-esp32c3-stm32f103c8t6.git
cd can-bus-esp32c3-stm32f103c8t6
```

### 2. Upload Transmitter Code (ESP32-C3)
- Open `TestESP32C3.ino` in Arduino IDE
- Select board: **ESP32C3 Dev Module**
- Select correct COM port
- Upload code
- Open Serial Monitor (115200 baud)
Expected output:
```
Send data 0: 142 Successful
Send data 1: 135 Successful
```

### 3. Upload Receiver Code (STM32F103C8T6)
- Open `TestSTM32F103C8T6.ino` in Arduino IDE
- Select board: **Generic STM32F1 series** → **BluePill F103C8**
- Select Upload Method: **STLink** or **Serial**
- Upload code

### 4. Testing
The OLED display will show:
```
Data 0: 142
Data 1: 135
Count: [increments each time]
```
If no data received, display shows:
```
ERROR: No data
```

## 8. Project Structure

```
can-bus-esp32c3-stm32f103c8t6/
├── TestESP32C3.ino              # Transmitter code
├── TestSTM32F103C8T6.ino        # Receiver code
└── README.md
```

## 9. Customization

### Change CAN ID or Data (Transmitter)
```cpp
canMsg.can_id = 0x123;    // New CAN ID
canMsg.data[0] = 0xFF;    // New data byte 0
canMsg.data[1] = 0xAA;    // New data byte 1
```

### Change Detection Values (Receiver)
```cpp
if (x == 255 && y == 170) Count = Count + 1;  // Match new values
```

### Change CAN Bus Speed (Both devices)
```cpp
mcp2515.setBitrate(CAN_500KBPS, MCP_8MHZ);  // 500 KBPS
```

## 10. Technical Details

### ESP32-C3 SPI Configuration
- Uses FSPI peripheral
- Custom pin mapping for flexible GPIO usage
- Software CS control

### STM32F103C8T6 I2C Configuration
- Uses Wire library (I2C1)
- Default pins: PB6 (SCL), PB7 (SDA)
- OLED refresh rate: ~1 second

## Author

Truong Van An

## References

- [MCP2515 Datasheet](https://www.microchip.com/wwwproducts/en/MCP2515)
- [ESP32-C3 Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32c3/)
- [STM32F103 Reference Manual](https://www.st.com/resource/en/reference_manual/cd00171190.pdf)
- [SSD1306 OLED Datasheet](https://cdn-shop.adafruit.com/datasheets/SSD1306.pdf)

## Contributing

Pull requests are welcome. For major changes, please open an issue first to discuss what you would like to change.

## Acknowledgments

- autowp for the excellent MCP2515 Arduino library
- Adafruit for GFX and SSD1306 libraries
