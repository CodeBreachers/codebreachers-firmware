# ESP8266 Sensor Data Logger

This Arduino sketch enables an ESP8266 microcontroller to send sensor data to Firebase Realtime Database via WiFi connection.

## Features

- WiFi connectivity with ESP8266
- Firebase Realtime Database integration
- Serial communication for data input
- JSON data formatting
- Error handling and validation

## Hardware Requirements

- ESP8266 development board (NodeMCU, Wemos D1 Mini, etc.)
- USB cable for programming and power
- Computer with Arduino IDE installed

## Software Requirements

- Arduino IDE (version 1.8.0 or later)
- ESP8266 board package for Arduino IDE
- Firebase ESP8266 Client library

## Setup Instructions

### 1. Install Arduino IDE

1. Download Arduino IDE from [arduino.cc](https://www.arduino.cc/en/software)
2. Install the IDE following the platform-specific instructions

### 2. Install ESP8266 Board Package

1. Open Arduino IDE
2. Go to **File** → **Preferences**
3. In the "Additional Boards Manager URLs" field, add:
   ```
   http://arduino.esp8266.com/stable/package_esp8266com_index.json
   ```
4. Go to **Tools** → **Board** → **Boards Manager**
5. Search for "ESP8266" and install the "ESP8266 by ESP8266 Community" package
6. Select your ESP8266 board from **Tools** → **Board** → **ESP8266 Boards**

### 3. Install Required Libraries

1. Open Arduino IDE
2. Go to **Tools** → **Manage Libraries**
3. Search for and install the following libraries:
   - **Firebase ESP8266 Client** by Mobizt
   - **ArduinoJson** by Benoit Blanchon (dependency)

### 4. Configure Firebase Project

1. Go to [Firebase Console](https://console.firebase.google.com/)
2. Create a new project or select existing project
3. Enable Realtime Database:
   - Go to **Realtime Database** in the left sidebar
   - Click **Create Database**
   - Choose your security rules (start with test mode for development)
4. Get your project credentials:
   - Go to **Project Settings** (gear icon)
   - In the **General** tab, find your project ID
   - In the **Service Accounts** tab, generate a new private key
   - Note down your database URL (format: `https://PROJECT_ID.firebaseio.com`)

### 5. Configure the Code

Before uploading, you need to replace the placeholder values in `sensorCode.ino`:

```cpp
// Replace these with your actual values:
#define WIFI_SSID     "YOUR_WIFI_NETWORK_NAME"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
#define FIREBASE_HOST "YOUR_PROJECT_ID.firebaseio.com"
#define FIREBASE_AUTH "YOUR_FIREBASE_AUTH_TOKEN"
```

**Database Path Configuration:**
```cpp
// Update this path to match your Firebase database structure:
String path = "/your/path/here";
```

### 6. Upload the Code

1. Connect your ESP8266 to your computer via USB
2. Select the correct board and port in Arduino IDE:
   - **Tools** → **Board** → Select your ESP8266 board
   - **Tools** → **Port** → Select the correct COM port
3. Click the **Upload** button (arrow icon) or press `Ctrl+U`
4. Wait for the upload to complete

### 7. Monitor Serial Output

1. Open the Serial Monitor: **Tools** → **Serial Monitor**
2. Set baud rate to **9600**
3. You should see connection status messages

## Usage

### Data Input Format

Send data through the Serial Monitor in the following format:
```
count,timestamp
```

**Examples:**
```
25,2024-01-15T10:30:00Z
100,1642248600
42,2024-01-15T14:22:33.123Z
```

### Expected Behavior

1. ESP8266 connects to WiFi
2. Establishes connection to Firebase
3. Waits for serial input
4. Validates input format
5. Sends data to Firebase Realtime Database
6. Reports success or error status

### Troubleshooting

**WiFi Connection Issues:**
- Verify WiFi credentials are correct
- Check if the network is 2.4GHz (ESP8266 doesn't support 5GHz)
- Ensure the network is within range

**Firebase Connection Issues:**
- Verify Firebase project configuration
- Check if the database URL is correct
- Ensure the auth token is valid
- Check Firebase security rules

**Serial Communication Issues:**
- Verify baud rate is set to 9600
- Check USB cable connection
- Try different COM port

**Data Format Issues:**
- Ensure input follows the exact format: `count,timestamp`
- Count must be a valid integer
- Timestamp can be any string format

## Project Structure

```
codebreachers-firmware/
├── sensorCode.ino          # Main Arduino sketch
└── README.md              # This documentation
```

## Security Notes

⚠️ **Important Security Considerations:**

- Never commit real credentials to version control
- Use environment variables or separate config files for production
- Regularly rotate Firebase auth tokens
- Implement proper Firebase security rules
- Consider using Firebase Authentication for better security

## Dependencies

- **ESP8266WiFi.h** - Built-in WiFi functionality
- **FirebaseESP8266.h** - Firebase integration library
- **ArduinoJson** - JSON handling (automatically included)

## License

This project is part of the CodeBreachers firmware suite. Please refer to your organization's licensing terms.

## Support

For technical support or questions about this firmware, please contact your development team or refer to the project documentation.
