# ESP32 Bluetooth Motor Position Controller

A motor position control system using an ESP32, AS5600 magnetic encoder, and PID controller. The target motor angle can be controlled wirelessly using Bluetooth.

<img width="1536" height="1024" alt="DIY Electronics to Protractor Dial" src="https://github.com/user-attachments/assets/5143a1fc-ded5-4b56-bea3-e84ebc9e72e1" />

### Features
- Bluetooth angle control
- Real-time motor position feedback
- PID-based position control
- Bidirectional motor control
- AS5600 magnetic angle sensing

### Hardware
- ESP32
- AS5600 Magnetic Encoder
- DC Motor
- Motor Driver
- Power Supply

### Libraries
- Wire
- AS5600
- PID_v1
- BluetoothSerial

### How to Use
1. Upload the code to the ESP32.
2. Connect to the Bluetooth device named `ESP32_Motor`.
3. Send a target angle followed by a newline (e.g., `90`).
4. The motor moves towards the target angle.
5. Current motor position is continuously transmitted through Bluetooth.

### Control Parameters
- Kp = 1.8
- Ki = 0.0
- Kd = 0.8

