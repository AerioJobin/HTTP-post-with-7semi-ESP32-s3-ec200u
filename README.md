# HTTP POST with 7Semi ESP32-S3 EC200U

![ESP32](https://img.shields.io/badge/ESP32-S3-blue)
![EC200U](https://img.shields.io/badge/EC200U-4G%20Module-green)
![Language](https://img.shields.io/badge/language-C%2B%2B-orange)

## 📋 Overview

This project demonstrates HTTP POST requests using the ESP32-S3 microcontroller with the EC200U 4G/LTE module from 7Semi. The implementation enables IoT devices to send data to remote servers over cellular networks.

## 🔧 Hardware Requirements

- **ESP32-S3** Development Board
- **EC200U 4G/LTE Module** (7Semi)
- USB Cable for programming
- 4G SIM Card with active data plan
- Stable power supply (5V recommended)

## 📌 Pin Configuration

According to the hardware manual, the processors are internally linked via specific pins:

- **GPIO 13** → ESP32 TX (Transmit)
- **GPIO 12** → ESP32 RX (Receive)  
- **GPIO 10** → Power Key (ON/OFF)

## 📁 Project Structure

```
├── HTTPPOST/
│   ├── HTTPpost.ino          # Version 1.0 - Basic HTTP POST
│   └── serial monitir.png    # Serial monitor output
├── HTTPPOST1.2/
│   ├── HTTPPOST1.2.ino       # Version 1.2 - Enhanced features
│   ├── serial monitir.png    # Serial monitor output v1
│   └── serial monitor.png    # Serial monitor output v2
└── README.md
```

## 🚀 Features

### Version 1.0 (HTTPPOST)
- Basic HTTP POST implementation
- Serial communication with EC200U module
- AT command interface
- Network registration verification

### Version 1.2 (HTTPPOST1.2)
- Enhanced error handling
- Improved AT command sequencing
- Better network stability
- Connection status monitoring

## ⚙️ Installation & Setup

### 1. Arduino IDE Setup
```bash
# Install ESP32 board support
# File > Preferences > Additional Board Manager URLs:
https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
```

### 2. Board Configuration
- **Board:** ESP32S3 Dev Module
- **Upload Speed:** 115200
- **USB CDC On Boot:** Enabled
- **Port:** Select your COM port

### 3. Insert SIM Card
Ensure your SIM card:
- Has an active data plan
- PIN lock is disabled
- Supports 4G/LTE networks

### 4. Upload Code
1. Open `HTTPPOST1.2.ino` (recommended latest version)
2. Configure your server endpoint in the code
3. Upload to ESP32-S3
4. Open Serial Monitor (115200 baud)

## 💻 Usage

### Basic Operation
```cpp
// The code automatically:
1. Initializes serial communication
2. Powers on the EC200U module
3. Checks network registration
4. Configures HTTP parameters
5. Sends POST request
6. Displays response
```

### AT Commands Used
```
AT                    # Check module response
AT+CPIN?             # Check SIM status
AT+CREG?             # Check network registration
AT+QHTTPCFG          # Configure HTTP parameters
AT+QHTTPURL          # Set URL
AT+QHTTPPOST         # Execute POST request
AT+QHTTPREAD         # Read HTTP response
```

## 📊 Serial Monitor Output

The serial monitor displays:
- Module initialization status
- Network registration progress
- HTTP connection status
- Server response
- Error messages (if any)

![Serial Monitor Output](./HTTPPOST1.2/serial%20monitor.png)

## 🐛 Troubleshooting

### Common Issues

**Module not responding:**
- Check power supply (EC200U requires stable 5V)
- Verify GPIO connections
- Try manual reset with power key

**Network registration fails:**
- Verify SIM card is active
- Check antenna connection
- Ensure good cellular signal
- Wait longer for network registration (up to 60s)

**HTTP POST fails:**
- Verify server URL is correct
- Check firewall settings
- Ensure APN is configured correctly
- Verify SIM has data allowance

**Compilation errors:**
- Citation markers in code blocks cause errors
- Ensure all libraries are installed
- Check ESP32 board package version

## 📚 Dependencies

No external libraries required - uses built-in ESP32 Serial communication.

## 🔗 Useful Resources

- [EC200U AT Commands Manual](https://www.quectel.com/product/ec200u)
- [ESP32-S3 Datasheet](https://www.espressif.com/en/products/socs/esp32-s3)
- [7Semi Documentation](https://www.7semi.com)

## 📝 Version History

- **v1.2** - Enhanced error handling and stability improvements
- **v1.0** - Initial release with basic HTTP POST functionality

## 🤝 Contributing

Feel free to:
- Report bugs
- Suggest new features
- Submit pull requests
- Improve documentation

## 📄 License

This project is open-source and available for educational and commercial use.

## 👨‍💻 Author

**Aerio Jobin Momin**
- GitHub: [@AerioJobin](https://github.com/AerioJobin)

## 📧 Contact

For questions or support, please open an issue on GitHub.

---

**Note:** This project was developed and tested with ESP32-S3 and EC200U module. Results may vary with different hardware configurations.
