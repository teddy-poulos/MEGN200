#include "WifiPort2.h"
#include <Servo.h>
Servo xservo;
Servo yservo;

// A structure, similar to our servo and stepper motors, but this one conatins variables to be transmitted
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

const int xaxis1 = 14;
const int yaxis1 = 15;
const int button1 = 6;
const int xaxis2 = 16;
const int yaxis2 = 17;
const int button2 = 7;
int servoanglex = 10;
int servoangley = 70;

void setup() {
  //DONT USE PIN13 FOR ANY SENSOR OR ACTUATORS
  pinMode(xaxis1, INPUT);
  pinMode(yaxis1, INPUT);
  pinMode(button1,INPUT_PULLUP);
  pinMode(xaxis2, INPUT);
  pinMode(yaxis2, INPUT);
  pinMode(button2,INPUT_PULLUP);
  delay(20);
  Serial.begin(115200);  //preferred transmission rate for Arduino UNO R4

  WifiSerial.begin("48_UPDATE_FOR_YOUR_GROUP", "48_UPDATE", WifiPortType::Transmitter);
  // WifiSerial.begin("48_UPDATE_FOR_YOUR_GROUP", "48_UPDATE", WifiPortType::Receiver);
  //WifiSerial.begin("48_UPDATE_FOR_YOUR_GROUP", "48_UPDATE", WifiPortType::Emulator); // one board to rule them all debugging
}

void loop() {


  if (WifiSerial.getPortType() == WifiPortType::Transmitter || WifiSerial.getPortType() == WifiPortType::Emulator) {
    WifiSerial.autoReconnect();//try and connect

    //Tx stuff below
    data.J1X = analogRead(xaxis1);
    data.J1Y = analogRead(yaxis1);
    data.J1B = digitalRead(button1);
    data.J2X = analogRead(xaxis2);
    data.J2Y = analogRead(yaxis2);
    data.J2B = digitalRead(button2); // analogRead(A0);
    Serial.println("Sent: ");
    Serial.print("Joystick 1: " );
    Serial.print(data.J1X);
    Serial.print(", ");
    Serial.print(data.J1Y);
    Serial.print(", ");
    Serial.println(data.J1B);
    Serial.print("Joystick 2: " );
    Serial.print(data.J2X);
    Serial.print(", ");
    Serial.print(data.J2Y);
    Serial.print(", ");
    Serial.println(data.J2B);
    //Tx stuff above


    if (!WifiSerial.sendData(data))//check and see if connection is established and data is sent
      Serial.println("Wifi Send Problem");//oh no it didn't send --> it iwll try and re-connect at the start of the loop

  }


  
  if ((WifiSerial.getPortType() == WifiPortType::Receiver || WifiSerial.getPortType() == WifiPortType::Emulator) && WifiSerial.checkForData()) {

    data = WifiSerial.getData();//received and unpack data structure

    //all Rx stuff below
    Serial.println("Received: " );
    Serial.print("Joystick 1: " );
    Serial.print(data.J1X);
    Serial.print(", ");
    Serial.print(data.J1Y);
    Serial.print(", ");
    Serial.println(data.J1B);
    Serial.print("Joystick 2: " );
    Serial.print(data.J2X);
    Serial.print(", ");
    Serial.print(data.J2Y);
    Serial.print(", ");
    Serial.println(data.J2B); 
    //all RX stuff above
}
