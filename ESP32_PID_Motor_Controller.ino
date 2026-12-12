#include <Wire.h>
#include <AS5600.h>
#include <PID_v1.h>
#include "BluetoothSerial.h"

AS5600 as5600;
BluetoothSerial SerialBT;

const int IN1 = 18;
const int IN2 = 19;

double Setpoint, Input, Output;

// මෝටරය රත් වෙන එක නවත්තන්න Ki බිංදුව කරලා තියෙනවා
double Kp = 1.8; 
double Ki = 0.0; // <--- මේක බිංදුවම තියන්න
double Kd = 0.8;

PID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd, REVERSE);

String btData = ""; 
bool motorActive = false; 

void setup() {
  Serial.begin(115200);
  Wire.begin(); 
  
  SerialBT.begin("ESP32_Motor"); 
  Serial.println("Bluetooth Started!");

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  
  as5600.begin(4); 
  
  myPID.SetMode(AUTOMATIC);
  myPID.SetOutputLimits(-150, 150); 
  
  delay(500); 
  int rawAngle = as5600.readAngle(); 
  Input = rawAngle * (360.0 / 4096.0); 
  Setpoint = Input; 
}

void loop() {
  while (SerialBT.available()) {
    char incomingChar = SerialBT.read();
    if (incomingChar == '\n') { 
      Setpoint = btData.toInt(); 
      motorActive = true; 
      btData = ""; 
    } else {
      btData += incomingChar; 
    }
  }

  int rawAngle = as5600.readAngle(); 
  Input = rawAngle * (360.0 / 4096.0); 
  
  myPID.Compute();
  
  if (motorActive) {
    double error = fabs(Setpoint - Input);
    

    if (error < 6.0) { 
      motorDrive(0); 
    } else {
      motorDrive(Output);
    }
  } else {
    motorDrive(0);
  }

  static unsigned long lastPrintTime = 0;
  if (millis() - lastPrintTime > 200) { 
    Serial.print("Target: ");
    Serial.print(Setpoint);
    Serial.print("  |  Current Angle: ");
    Serial.print(Input);
    
    if(motorActive){
       Serial.print("  |  Motor: ACTIVE (");
       Serial.print(Output);
       Serial.println(")");
    } else {
       Serial.println("  |  Motor: OFF");
    }

    SerialBT.println(Input); 
    lastPrintTime = millis();
  }
  
  delay(10);
}

void motorDrive(double pwm) {
  int minPWM = 90; 
  
  if (pwm > 0) {
    if (pwm < minPWM) pwm = minPWM; 
    analogWrite(IN1, pwm);
    analogWrite(IN2, 0);
  } 
  else if (pwm < 0) {
    if (fabs(pwm) < minPWM) pwm = -minPWM; 
    analogWrite(IN1, 0);
    analogWrite(IN2, fabs(pwm));
  } 
  else {
    analogWrite(IN1, 0);
    analogWrite(IN2, 0);
  }
}
