#include <ESP32Servo.h>
Servo servo[6];
char ch;
int arr[6]={0,0,0,0,0,0};

void setup()
{
  servo[0].attach(13);
  servo[1].attach(12);
  servo[2].attach(14);
  servo[3].attach(27);
  servo[4].attach(26);
  servo[5].attach(25);
  servo[0].write(60);
  servo[1].write(60);
  servo[2].write(0);
  servo[3].write(0);
  servo[4].write(60);
  servo[5].write(60);
  Serial.begin(9600); 
  
}


void loop()
{
  Serial.println("Enter a character"); 
  while (Serial.available() == 0){}
  ch=Serial.read();
  Serial.print("Character Recieved: ");
  Serial.println(ch);
    switch(ch)
  {
    case 'a': arr[0]=1;arr[1]=0;arr[2]=0;arr[3]=0;arr[4]=0;arr[5]=0;break;
    case 'b': arr[0]=1;arr[1]=1;arr[2]=0;arr[3]=0;arr[4]=0;arr[5]=0;break;
    case 'c': arr[0]=1;arr[1]=0;arr[2]=0;arr[3]=1;arr[4]=0;arr[5]=0;break;
    case 'd': arr[0]=1;arr[1]=0;arr[2]=0;arr[3]=1;arr[4]=1;arr[5]=0;break;
    case 'e': arr[0]=1;arr[1]=0;arr[2]=0;arr[3]=0;arr[4]=1;arr[5]=0;break;
    case 'f': arr[0]=1;arr[1]=1;arr[2]=0;arr[3]=1;arr[4]=0;arr[5]=0;break;
    case 'g': arr[0]=1;arr[1]=1;arr[2]=0;arr[3]=1;arr[4]=1;arr[5]=0;break;
    case 'h': arr[0]=1;arr[1]=1;arr[2]=0;arr[3]=0;arr[4]=1;arr[5]=0;break;
    case 'i': arr[0]=0;arr[1]=1;arr[2]=0;arr[3]=1;arr[4]=0;arr[5]=0;break;
    case 'j': arr[0]=0;arr[1]=1;arr[2]=0;arr[3]=1;arr[4]=1;arr[5]=0;break;
    case 'k': arr[0]=1;arr[1]=0;arr[2]=1;arr[3]=0;arr[4]=0;arr[5]=0;break;
    case 'l': arr[0]=1;arr[1]=1;arr[2]=1;arr[3]=0;arr[4]=0;arr[5]=0;break;
    case 'm': arr[0]=1;arr[1]=0;arr[2]=1;arr[3]=1;arr[4]=0;arr[5]=0;break;
    case 'n': arr[0]=1;arr[1]=0;arr[2]=1;arr[3]=1;arr[4]=1;arr[5]=0;break;
    case 'o': arr[0]=1;arr[1]=0;arr[2]=1;arr[3]=0;arr[4]=1;arr[5]=0;break;
    case 'p': arr[0]=1;arr[1]=1;arr[2]=1;arr[3]=1;arr[4]=0;arr[5]=0;break;
    case 'q': arr[0]=1;arr[1]=1;arr[2]=1;arr[3]=1;arr[4]=1;arr[5]=0;break;
    case 'r': arr[0]=1;arr[1]=0;arr[2]=0;arr[3]=0;arr[4]=0;arr[5]=0;break;
    case 's': arr[0]=0;arr[1]=1;arr[2]=1;arr[3]=1;arr[4]=0;arr[5]=0;break;
    case 't': arr[0]=0;arr[1]=1;arr[2]=1;arr[3]=1;arr[4]=1;arr[5]=0;break;
    case 'u': arr[0]=1;arr[1]=0;arr[2]=1;arr[3]=0;arr[4]=0;arr[5]=1;break;
    case 'v': arr[0]=1;arr[1]=1;arr[2]=1;arr[3]=0;arr[4]=0;arr[5]=1;break;
    case 'w': arr[0]=0;arr[1]=1;arr[2]=0;arr[3]=1;arr[4]=1;arr[5]=1;break;
    case 'x': arr[0]=1;arr[1]=0;arr[2]=1;arr[3]=1;arr[4]=0;arr[5]=1;break;
    case 'y': arr[0]=1;arr[1]=0;arr[2]=1;arr[3]=1;arr[4]=1;arr[5]=1;break;
    case 'z': arr[0]=1;arr[1]=0;arr[2]=1;arr[3]=0;arr[4]=1;arr[5]=1;break;
    default: arr[0]=0;arr[1]=0;arr[2]=0;arr[3]=0;arr[4]=0;arr[5]=0;break;
  }
  for(int i=0;i<6;i++)
  {
    Serial.print(" ");
    Serial.print(arr[i]);
    if(arr[i]==1)
    {
      if (i==0||i==5||i==4||i==1)servo[i].write(0);
      
      else servo[i].write(60);
    }
    else
    {
      if (i==0||i==5||i==4||i==1)servo[i].write(60);
      
      else servo[i].write(0);
    }
  }
  Serial.println(" ");
  Serial.println("Corresponding Pins have been actuated"); 
  Serial.println("-------------------------");
  ch=Serial.read();
  ch=Serial.read();
  delay(1000);
}
