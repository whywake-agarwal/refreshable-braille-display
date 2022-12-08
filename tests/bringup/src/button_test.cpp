#include <Arduino.h>
#include <SparkFunSX1509.h>
#include<Wire.h>
const int b1=0;
const int b2=1;
const int b3=2;
const int b4=3;
const int b5=4;
const int b6=5;
const int enter=6;
const int backspace=35;
const int Front_button = 7; // the number of the pushbutton pin FRONT
const int Back_button = 8; // the number of the pushbutton pin BACK

//IO Expander
const byte SX1509_ADDRESS = 0x3E;
SX1509 io;
#define SDA 4
#define SCL 15
TwoWire I2C = TwoWire(0);
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
    //IO Expander Setup
  I2C.begin(SDA, SCL, 100000);
   if (io.begin(SX1509_ADDRESS,I2C) == false)
  {
    Serial.println("Failed to communicate. Check wiring and address of SX1509.");
    while (1)
      ; // If we fail to communicate, loop forever.
  }
  else
  {
    Serial.println("successful");
  }
  io.pinMode(b1, INPUT_PULLUP);
  io.pinMode(b2, INPUT_PULLUP);
  io.pinMode(b3, INPUT_PULLUP);
  io.pinMode(b4, INPUT_PULLUP);
  io.pinMode(b5, INPUT_PULLUP);
  io.pinMode(b6, INPUT_PULLUP);
  io.pinMode(enter, INPUT_PULLUP);
  io.pinMode(Front_button, INPUT_PULLUP);
  io.pinMode(Back_button, INPUT_PULLUP);
  pinMode(backspace, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.println("B1  B2  B3  B4  B5  B6  Enter Backspace Front Back");
  Serial.print(io.digitalRead(b1));
  Serial.print("   ");
  Serial.print(io.digitalRead(b2));
  Serial.print("   ");
  Serial.print(io.digitalRead(b3));
  Serial.print("   ");
  Serial.print(io.digitalRead(b4));
  Serial.print("    ");
  Serial.print(io.digitalRead(b5));
  Serial.print("   ");
  Serial.print(io.digitalRead(b6));
  Serial.print("   ");
  Serial.print(io.digitalRead(enter));
  Serial.print("      ");
  Serial.print(digitalRead(backspace));
  Serial.print("     ");
  Serial.print(io.digitalRead(Front_button));
  Serial.print("     ");
  Serial.println(io.digitalRead(Back_button));
}