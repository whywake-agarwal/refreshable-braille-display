#include <ESP32Servo.h>
Servo servo[6];
void setup() {
  // put your setup code here, to run once:
  servo[0].attach(2);
  /*
  servo[1].attach(12);
  servo[2].attach(14);
  servo[3].attach(33);
  servo[4].attach(32);
  servo[5].attach(2);
  servo[0].write(30);
  servo[1].write(0);  
  servo[2].write(0);
  servo[3].write(0);
  servo[4].write(30);
  servo[5].write(30);
  */

}

void loop() {
  servo[0].write(30);
  /*
  servo[1].write(0);
  servo[2].write(0);
  servo[3].write(0);
  servo[4].write(30);
  servo[5].write(30);
  */
  delay(3500);
  servo[0].write(0);
  /*
  servo[1].write(30);
  servo[2].write(30);
  servo[3].write(30);
  servo[4].write(0);
  servo[5].write(0);
  */
  delay(3500);
}