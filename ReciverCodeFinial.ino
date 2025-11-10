#include "WifiPort2.h"
#include <Servo.h>
Servo xservo;
Servo yservo;
//ColeBot1
// A structure, similar to our servo and stepper motors, but this one conatins variables to be transmitted
int enable1 = 6; // the PWM-capable digital pin the transistor is attached to
int dir11 = 7;   // direction 1 pin
int dir21 = 5;   // direction 2 pin
int enable2 = 3; // the PWM-capable digital pin the transistor is attached to
int dir12 = 2;   // direction 1 pin
int dir22 = 4;   // direction 2 pin
int intensity = 0;
int intensity2 = 0;
int servoanglex = 30;
int servoangley = 70;
const int xaxis1 = 14;
const int yaxis1 = 15;
const int xaxis2 = 16;
const int yaxis2 = 17;
// Any variable you want to transmit/recieve must be initalized in the DataPacket structure
struct DataPacket {

  int J1X;
  int J1Y;
  int J1B;
  int J2X;
  int J2Y;
  int J2B;  //an initial check to show successful transmission
                    //YOU should wire up a simple resistor (220 ohm) circuit and manually probe it with a wire connected to A0
  //int OtherThing;
  //float AndAnotherThing;
  //char YetAnotherThing;


} data;

//gloabl vars are outside datapacket

WifiPort<DataPacket> WifiSerial;

void setup() {
  //DONT USE PIN13 FOR ANY SENSOR OR ACTUATORS
  Serial.begin(115200);  //preferred transmission rate for Arduino UNO R4

  // WifiSerial.begin("ssid_UPDATE_FOR_YOUR_GROUP", "password_UPDATE", WifiPortType::Transmitter);
   WifiSerial.begin("48_UPDATE_FOR_YOUR_GROUP", "48_UPDATE", WifiPortType::Receiver);
  //WifiSerial.begin("48_UPDATE_FOR_YOUR_GROUP", "48_UPDATE", WifiPortType::Emulator); // one board to rule them all debugging
  //Motor Set up
  pinMode(enable1,OUTPUT); // set digital pin modes to output
  pinMode(dir11,OUTPUT);
  pinMode(dir21,OUTPUT);
  pinMode(enable2,OUTPUT); // set digital pin modes to output
  pinMode(dir12,OUTPUT);
  pinMode(dir22,OUTPUT);
  //Servo Setup
  xservo.attach(A1); 
  xservo.write(servoanglex); 
  yservo.attach(A0); 
  yservo.write(servoangley); 

}

void loop() {

  if (WifiSerial.getPortType() == WifiPortType::Transmitter || WifiSerial.getPortType() == WifiPortType::Emulator) {
    WifiSerial.autoReconnect();//try and connect

    //Tx stuff below


    //Tx stuff above


    if (!WifiSerial.sendData(data))//check and see if connection is established and data is sent
      Serial.println("Wifi Send Problem");//oh no it didn't send --> it iwll try and re-connect at the start of the loop

  }


  
  if ((WifiSerial.getPortType() == WifiPortType::Receiver || WifiSerial.getPortType() == WifiPortType::Emulator) && WifiSerial.checkForData()) {

    data = WifiSerial.getData();//received and unpack data structure

    //all Rx stuff below
    //Motor Control
    Serial.print("Received: " );
    //Serial.print(data.J1Y);
    //Serial.print("  ");
    //Serial.println(data.J1X);
    intensity = map(data.J1X, 0,1023,-255,255);
    intensity2 = map(data.J1Y, 0,1023,-255,255);
    coleMOVE(data.J1X,data.J1Y);
    delay(10);
    // Dance
    if (data.J1B == 0){
      //360
      digitalWrite(dir11, LOW);
      digitalWrite(dir21, HIGH);
      analogWrite(enable1,255);
      digitalWrite(dir12, HIGH);
      digitalWrite(dir22, LOW);
      analogWrite(enable2,255);
      delay(1500);
      digitalWrite(dir11, LOW);
      digitalWrite(dir21, LOW);
      analogWrite(enable1, 0);
      digitalWrite(dir12, LOW);
      digitalWrite(dir22, LOW);
      analogWrite(enable2, 0);
      yservo.write(100);
      delay(500);
      xservo.write(10);
      delay(250);
      xservo.write(60);
      delay(250);
      yservo.write(70);
      delay(1000);
      yservo.write(100);
      delay(500);
      xservo.write(10);
      delay(250);
      xservo.write(60);
      delay(250);
      digitalWrite(dir11, HIGH);
      digitalWrite(dir21, LOW);
      analogWrite(enable1, 255);
      digitalWrite(dir12, LOW);
      digitalWrite(dir22, HIGH);
      analogWrite(enable2, 255);
      delay(1500);
      digitalWrite(dir11, LOW);
      digitalWrite(dir21, LOW);
      analogWrite(enable1, 0);
      digitalWrite(dir12, LOW);
      digitalWrite(dir22, LOW);
      analogWrite(enable2, 0);
      yservo.write(100);
      delay(500);
      xservo.write(10);
      delay(250);
      xservo.write(60);
      delay(250);
      yservo.write(70);
      delay(1000);
      yservo.write(100);
      delay(500);
      xservo.write(10);
      delay(250);
      xservo.write(60);
      delay(250);

    }
    //Servo control
    int xValue = data.J2X;
    int yValue = data.J2Y;

    if (yValue < 450) {
      // Close direction
      servoangley -= 3;
      if (servoangley < 55) {
        servoangley = 55;
      }
      yservo.write(servoangley);
      delay(20);
    }
    else if (yValue > 600) {
      // Open direction
      servoangley += 3;
      if (servoangley > 120) {
        servoangley = 120;
      }
      yservo.write(servoangley);
      delay(20);
    }


    if (xValue < 300) {
      // Close direction
      servoanglex -= 3;
      if (servoanglex < 10) {
        servoanglex = 10;
      }
      
      xservo.write(servoanglex);
      delay(20);
    }
    else if (xValue > 700) {
      // Open direction
      servoanglex += 3;
      if (servoanglex > 60) {
        servoanglex = 60;
      }
      xservo.write(servoanglex);
      delay(20);
    }
      Serial.println(servoangley);
      Serial.println(servoanglex);
    }
    
  }
    //all RX stuff above
  
   // update delay after you get it working to be a smaller number like 10ms to account for WiFi transmission overhead



int coleMOVE(int joy_val, int joy_val2){
  
  if (joy_val > 470 && joy_val < 550 && joy_val2 > 470 && joy_val2 < 550){ // deadzone for no momvement
    digitalWrite(dir11, LOW);
    digitalWrite(dir21, LOW);
    analogWrite(enable1, 0);
    digitalWrite(dir12, LOW);
    digitalWrite(dir22, LOW);
    analogWrite(enable2, 0);
  }
  if (joy_val <= 490 && joy_val2 > 470 && joy_val2 < 550) { //Backwards
    digitalWrite(dir11, HIGH);
    digitalWrite(dir21, LOW);
    analogWrite(enable1, abs(intensity));
    digitalWrite(dir12, HIGH);
    digitalWrite(dir22, LOW);
    analogWrite(enable2, abs(intensity));
    
  }
  if (joy_val >= 550 && joy_val2 > 470 && joy_val2 < 550){ // Forwards
    digitalWrite(dir11, LOW);
    digitalWrite(dir21, HIGH);
    analogWrite(enable1, abs(intensity));
    digitalWrite(dir12, LOW);
    digitalWrite(dir22, HIGH);
    analogWrite(enable2, abs(intensity));
    
  }
  if (joy_val2 <= 520 && joy_val > 470 && joy_val < 550){ // clockwise rotation
    digitalWrite(dir11, LOW);
    digitalWrite(dir21, HIGH);
    analogWrite(enable1, abs(intensity2)/3);
    digitalWrite(dir12, HIGH);
    digitalWrite(dir22, LOW);
    analogWrite(enable2, abs(intensity2)/3);
    
  }
  if (joy_val2 >= 470 && joy_val > 470 && joy_val < 550){ // clockwise rotation
    digitalWrite(dir11, HIGH);
    digitalWrite(dir21, LOW);
    analogWrite(enable1, abs(intensity2)/3);
    digitalWrite(dir12, LOW);
    digitalWrite(dir22, HIGH);
    analogWrite(enable2, abs(intensity2)/3);
    
  }

}