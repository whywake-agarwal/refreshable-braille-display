#include<ESP32Servo.h>
#ifdef __cplusplus
  extern "C"{
#endif

  uint8_t temprature_sens_read() ;

#ifdef __cplusplus
}
#endif

uint8_t temprature_sens_read() ;
Servo servo[6];
unsigned long t;

//Setup

void setup()
{
  Serial.begin(115200);
  servo[0].attach(13);
  servo[1].attach(12);
  servo[2].attach(14);
  servo[3].attach(27);
  servo[4].attach(25);
  servo[5].attach(25);
  servo[0].write(0);
  servo[1].write(0);
  servo[2].write(0);
  servo[3].write(0);
  servo[4].write(0);
  servo[5].write(0);
}

//Loop

void loop()
{
  t=millis();
  servo[0].write(60);
  servo[1].write(60);
  servo[2].write(60);
  servo[3].write(60);
  servo[4].write(60);
  servo[5].write(60);
  delay(3000);
  if(t==60000 || t==180000 || t==360000 || t==600000 || t==1200000 || t==1800000)
  {
    Serial . print ("Temperature: ");
    //Convert temperature in F to C
    Serial.print((temprature_sens_read()- 32)/1.8);
    Serial.println("C");
    Serial.print("Time: ");
    Serial.print(t);
    Serial.println(" min");
  }
  servo[0].write(0);
  servo[1].write(0);
  servo[2].write(0);
  servo[3].write(0);
  servo[4].write(0);
  servo[5].write(0);
  delay(1000);
}