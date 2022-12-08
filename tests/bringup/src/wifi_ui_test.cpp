#include <Arduino.h>
#include<WiFi.h>

const char* ssid     = "Braille";
const char* password = "12345678";
WiFiServer server(80);
String html ="<!DOCTYPE html><html><head><style>h1 {display: block;font-size: 4em;margin-top: 0.67em;margin-bottom: 0.67em;margin-left: 0;margin-right: 0;font-weight: bold;}input,input::placeholder {font: 40px sans-serif;}</style></head><body style=\"background-color:#C8A2C8\"><center><br><br><h1 >Text to Braille</h1><form action=\"http://192.168.4.1:80\" method=\"get\"><input type=\"text\" id=\"text\" name=\"text\" placeholder=\"Enter a String\" required style=\"height:70px; width:400px\"/><br><br><input type=\"submit\" value=\"Send >\" style=\"height:100px; width:200px; background-color:#04aa6d;color:White;\"/></form><br><br><h1 >Braille to text</h1><form action=\"http://192.168.4.1:80\" method=\"get\"><input type=\"submit\" value=\"Recieve Input >\" style=\" height:100px;background-color:#04aa6d;color:White; white-space: nowrap;\"/></form></center></body></html>";
void Connect_WiFi()
{
WiFi.begin(ssid, password);
while(WiFi.status() != WL_CONNECTED)
{
delay(100);
}
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.print("Setting soft access point mode");
  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);
  server.begin();
}

void loop() {
  // put your main code here, to run repeatedly:
  WiFiClient client=server.available();
  if(client)
  {
    client.print(html);
    String request = client.readStringUntil('\r');
    if (request.indexOf("GET") >= 0){
      Serial.println(request);
      String s="Hi";
      client.print("<body><center><h2>");
      client.print(s);
      client.print("</h2></center><body>");
    }
    request="";
  }
}