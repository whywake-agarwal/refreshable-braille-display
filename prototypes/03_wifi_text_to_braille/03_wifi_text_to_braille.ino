#include <WiFi.h>
#include <ESP32Servo.h>

const char* ssid     = "Braille";
const char* password = "12345678";
String s;
WiFiServer server(80);
String html ="<!DOCTYPE html><html><body><center><h1>Braille Input</h1></center><center><form action=\"http://192.168.4.1:80\" method=\"get\"><input type=\"text\" id=\"text\" name=\"text\" placeholder=\"Enter a string\" required /><input type=\"submit\" value=\"Send\"/></form></center></body></html>";

Servo servo[6];
int arr[6]={0,0,0,0,0,0};

long long int t1,t2;

//const char* serverName = "http://192.168.4.1/";
void Connect_WiFi()
{
WiFi.begin(ssid, password);
while(WiFi.status() != WL_CONNECTED)
{
delay(100);
}
}

void setup()
{
  Serial.begin(115200);
  Serial.print("Setting soft access point mode");
  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);
  server.begin();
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

}

void brailledisplay(char ch){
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
  //t2=millis();
  Serial.println(" ");
  Serial.print(ch);
  Serial.println(" :Corresponding Pins have been actuated");
  //Serial.println("Response time: ");
  //Serial.print(t2-t1);
  //Serial.print("s");
  Serial.println("-------------------------");
}

void loop()
{
  int flag;
  WiFiClient client=server.available();
  if(client)
  {
    client.print(html);
    int l;
    String request = client.readStringUntil('\r');
    if (request.indexOf("GET /?text=") >= 0)
    { l=request.indexOf(" HTTP/1.1");
      Serial.println(l);
      s=request.substring(11,l);
      Serial.println(s);
      flag=1;
    request="";
    delay(1000);
    if(flag==1){
    for(int j=0;j<l-11;j++)
    {
      brailledisplay(s[j]);
      delay(3000);
    }
    flag=0;
    }
    }
  }
}
