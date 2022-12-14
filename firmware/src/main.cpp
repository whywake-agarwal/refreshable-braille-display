#include <Arduino.h>
#include <SparkFunSX1509.h>
#include <Wire.h>
#include <WiFi.h>
#include <ESP32Servo.h>
#include "AudioGeneratorAAC.h"
#include "AudioOutputI2S.h"
#include "AudioFileSourceSD.h"
#include "driver/i2s.h"
#include <SD.h>

// Servo Connections
#define ServoPin0 2
#define ServoPin1 13
#define ServoPin2 12
#define ServoPin3 14
#define ServoPin4 27
#define ServoPin5 33

// SD Card Connections
#define SD_CS 5
#define SPI_MOSI 23
#define SPI_MISO 19
#define SPI_SCK 18

// Audio Breakout I2S Connections
#define I2S_DOUT 22
#define I2S_BCLK 26
#define I2S_LRC 25

// Touch pin
const int touchPin = 32;
int threshold;

// Braille to text button connections
const int b1 = 0;
const int b2 = 1;
const int b3 = 2;
const int b4 = 3;
const int b5 = 4;
const int b6 = 5;
const int enter = 6;
const int backspace = 35;
const int Front_button = 7; // the number of the pushbutton pin FRONT
const int Back_button = 8;  // the number of the pushbutton pin BACK

// Initialize ESP8266 Audio Library classes
AudioGeneratorAAC *aac;
AudioFileSourceSD *file;
AudioOutputI2S *out;

// IO Expander
const byte SX1509_ADDRESS = 0x3E;
SX1509 io;
#define SDA 4
#define SCL 15
TwoWire I2C = TwoWire(0);

typedef struct
{
  String braille;
  char c;
  char *audiofilename;
} lut;

lut convert[28] = {
    {"100000", 'a', "/a.aac"}, {"110000", 'b', "/b.aac"}, {"100100", 'c', "/c.aac"}, {"100110", 'd', "/d.aac"}, {"100010", 'e', "/e.aac"}, {"110100", 'f', "/f.aac"}, {"110110", 'g', "/g.aac"}, {"110010", 'h', "/h.aac"}, {"010100", 'i', "/i.aac"}, {"010110", 'j', "/j.aac"}, {"101000", 'k', "/k.aac"}, {"111000", 'l', "/l.aac"}, {"101100", 'm', "/m.aac"}, {"101110", 'n', "/n.aac"}, {"101010", 'o', "/o.aac"}, {"111100", 'p', "/p.aac"}, {"111110", 'q', "/q.aac"}, {"111010", 'r', "/r.aac"}, {"011100", 's', "/s.aac"}, {"011110", 't', "/t.aac"}, {"101001", 'u', "/u.aac"}, {"111001", 'v', "/v.aac"}, {"010111", 'w', "/w.aac"}, {"101101", 'x', "/x.aac"}, {"101111", 'y', "/y.aac"}, {"101011", 'z', "/z.aac"}, {"000000", ' ', "/space.aac"}, {"000000", ' ', "/blank.aac"}};

Servo servo[6];
String word1 = "";
String arr;

const char *ssid = "Braille";
const char *password = "12345678";
WiFiServer server(80);
String html = "<!DOCTYPE html><html><head><style>h1 {display: block;font-size: 4em;margin-top: 0.67em;margin-bottom: 0.67em;margin-left: 0;margin-right: 0;font-weight: bold;}input,input::placeholder {font: 40px sans-serif;}</style></head><body style=\"background-color:#C8A2C8\"><center><br><br><h1 >Text to Braille</h1><form action=\"http://192.168.4.1:80\" method=\"get\"><input type=\"text\" id=\"text\" name=\"text\" placeholder=\"Enter a String\" required style=\"height:70px; width:400px\"/><br><br><input type=\"submit\" value=\"Send >\" style=\"height:100px; width:200px; background-color:#04aa6d;color:White;\"/></form><br><br><h1 >Braille to text</h1><form action=\"http://192.168.4.1:80\" method=\"get\"><input type=\"submit\" value=\"Recieve Input >\" style=\" height:100px;background-color:#04aa6d;color:White; white-space: nowrap;\"/></form></center></body></html>";
void Connect_WiFi()
{
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(100);
  }
}

String brailletotext();
void playsound(char *filename)
{
  delay(150);
  file->open(filename);
  delay(150);
  // out->SetGain(1);
  aac->begin(file, out);
  delay(150);
  while (aac->isRunning())
  {
    if (!aac->loop())
    {
      aac->stop();
      file->close();
      break;
    }
  }
}

void setup()
{

  // Wifi setup
  Serial.begin(115200);
  Serial.print("Setting soft access point mode");
  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);
  server.begin();

  // Servo Setup
  servo[0].attach(ServoPin0);
  servo[1].attach(ServoPin1);
  servo[2].attach(ServoPin2);
  servo[3].attach(ServoPin3);
  servo[4].attach(ServoPin4);
  servo[5].attach(ServoPin5);
  servo[0].write(50);
  servo[1].write(0);
  servo[2].write(0);
  servo[3].write(0);
  servo[4].write(50);
  servo[5].write(50);

  threshold = touchRead(touchPin) - 12;

  // Initialize SPI bus for microSD Card
  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH);
  SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI);
  if (!SD.begin(SD_CS))
  {
    Serial.println("Error accessing microSD card!");
    while (true)
      ;
  }

  // Initialising Audio
  out = new AudioOutputI2S();
  aac = new AudioGeneratorAAC();
  file = new AudioFileSourceSD();

  // IO Expander Setup
  I2C.begin(SDA, SCL, 100000);
  if (io.begin(SX1509_ADDRESS, I2C) == false)
  {
    Serial.println("Failed to communicate. Check wiring and address of SX1509.");
    while (1)
      ; // If we fail to communicate, loop forever.
  }
  playsound("/poweron.aac");
  Serial.println("successful");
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

void brailledisplay(char ch)
{
  if (ch == '+')
    ch = ' ';
  String s = (String)ch;
  s.toLowerCase();
  char f = s[0];
  int i = 0;
  for (i = 0; i < 27; i++)
  {
    if (f == convert[i].c)
    {
      arr = convert[i].braille;
      break;
    }
  }

  for (int j = 0; j < 6; j++)
  {
    delay(20);
    if (arr[j] == '1')
    {
      if (j == 0 || j == 5 || j == 4)
        servo[j].write(0);

      else if (j==1)
        servo[j].write(70);
      else
        servo[j].write(50);
    }
    else
    {
      if (j == 0 || j == 5 || j == 4)
        servo[j].write(50);

      else
        servo[j].write(0);
    }
  }
  playsound(convert[i].audiofilename);

  Serial.println((String)arr[0] + " " + (String)arr[3]);
  Serial.println((String)arr[1] + " " + (String)arr[4]);
  Serial.println((String)arr[2] + " " + (String)arr[5]);
  Serial.println(" ");
  Serial.print(f);
  Serial.println(" : Corresponding Pins have been actuated");
  Serial.println("-------------------------");
}

String brailletotext()
{
  while (1)
  {
    int backonce = 1;
    arr = "000000";
    while (io.digitalRead(enter))
    {
      if (arr[0] == '0' && io.digitalRead(b1) == 0)
      {
        while (io.digitalRead(b1) == 0);
        arr[0] = '1';
        backonce = 0;
      }

      if (arr[1] == '0' && io.digitalRead(b2) == 0)
      {
        while (io.digitalRead(b2) == 0);
        arr[1] = '1';
        backonce = 0;
      }

      if (arr[2] == '0' && io.digitalRead(b3) == 0)
      {
        while (io.digitalRead(b3) == 0);
        arr[2] = '1';
        backonce = 0;
      }

      if (arr[3] == '0' && io.digitalRead(b4) == 0)
      {
        while (io.digitalRead(b4) == 0);
        arr[3] = '1';
        backonce = 0;
      }

      if (arr[4] == '0' && io.digitalRead(b5) == 0)
      {
        while (io.digitalRead(b5) == 0);
        arr[4] = '1';
        backonce = 0;
      }

      if (arr[5] == '0' && io.digitalRead(b6) == 0)
      {
        while (io.digitalRead(b6) == 0);
        arr[5] = '1';
        backonce = 0;
      }

      if (digitalRead(backspace) == 0)
      {
        while (digitalRead(backspace) == 0);
        if (backonce && word1.length()>0)
        {
          int l = word1.length();
          String temp = "";
          for (int i = 0; i < l - 1; i++)
          {
            temp += word1[i];
          }
          word1 = temp;
          playsound("/backspace.aac");
        }
        else
          playsound("/clear.aac");
      backonce = 1;
      arr = "000000";
    }
  }
  Serial.println(arr);
  String s = arr;
  int l = word1.length();
  int i;
  Serial.println(s);
  for (i = 0; i < 27; i++)
  {
    if (s == convert[i].braille)
    {
      Serial.println(convert[i].c);
      if (word1[l - 1] == ' ' && convert[i].c == ' ')
      {
        String finalinput = word1;
        word1 = "";
        return finalinput;
      }
      word1 = word1 + convert[i].c;
      brailledisplay(convert[i].c);
      // playsound(convert[i].audiofilename);
      break;
    }
  }
  Serial.println(word1);
  Serial.println(word1.length());
  delay(500);
}
}
void endpinset(){
  playsound("/end.aac");
  servo[0].write(50);
  delay(20);
  servo[1].write(0);
  delay(20);
  servo[2].write(0);
  delay(20);
  servo[3].write(0);
  delay(20);
  servo[4].write(50);
  delay(20);
  servo[5].write(50);
}
void loop()
{
  WiFiClient client = server.available();
  if (client)
  {
    client.print(html);
    int l;
    String request = client.readStringUntil('\r');
    if (request.indexOf("GET /?text=") >= 0)
    {
      l = request.indexOf(" HTTP/1.1");
      Serial.println(l);
      String s = request.substring(11, l);
      Serial.println(s);
      playsound("/brailleoutput.aac");
      delay(500);
      for (int j = 0; j < l - 11;)
      {
        if (j < 0)
          j = 0;
        brailledisplay(s[j]);
        while ((touchRead(touchPin) > threshold) and io.digitalRead(Front_button) == HIGH and io.digitalRead(Back_button) == HIGH)
          ;
        if (io.digitalRead(Front_button) == LOW)
        {
          while (io.digitalRead(Front_button) == LOW)
            ;
          j++;
        }
        else if (io.digitalRead(Back_button) == LOW)
        {
          while (io.digitalRead(Back_button) == LOW)
            ;
          j--;
        }
        else
          j++;
        delay(1000);
      }
      endpinset();
    }
    else if (request.indexOf("GET /?") >= 0)
    {
      playsound("/brailleinput.aac");
      Serial.println(request);
      String s = brailletotext();
      client.print("<body><center><h1>");
      client.print(s);
      client.print("</h1></center><body>");
      endpinset();
    }
    request = "";
  }
}
