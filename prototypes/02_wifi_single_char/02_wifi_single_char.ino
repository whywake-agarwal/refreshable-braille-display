#include <WiFi.h>
//#include <HTTPClient.h>

const char* ssid     = "Braille";
const char* password = "12345678";
char ch;
WiFiServer server(80);
String html ="<!DOCTYPE html><html><body><center><h1>Braille Input</h1></center><center><form action=\"http://192.168.4.1:80\" method=\"get\"><input type=\"text\" id=\"text\" name=\"text\" maxlength=\"1\" placeholder=\"Enter a character\" required /><input type=\"submit\" value=\"Send\"/></form></center></body></html>";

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
}


void loop()
{
WiFiClient client=server.available();
//HTTPClient http;
if(client)
{
  client.print(html);
//http.begin(client, serverName);

String request = client.readStringUntil('\r');
if (request.indexOf("GET /?text=") >= 0)
{ ch=request[11];
  Serial.println(ch);
}
//String payload = http.getString();
//Serial.println(request);
//Serial.println(payload);
request="";
//http.end();
}
}
