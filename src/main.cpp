#include <Servo.h> 
#include "Arduino.h"
#include "LEGORemote.h"
#include "BLEDevice.h"
// #include "M5Atom.h" // M5 Atom by M5Stack
#include <M5Unified.h>
#include <FastLED.h>

#define LED_PIN 27
#define MATRIX_WIDTH  5
#define MATRIX_HEIGHT 5
#define NUM_LEDS      25

CRGB leds[NUM_LEDS];


int vel[2] = {90,90};
int acc[2] = {0,0};
static const int servoPin = 26;
static const int servoPin2 = 32;
static const bool autoServoMove = false;

Servo servo1;
Servo servo2;
LEGORemote myLEGORemote;
void drawControlerStatus();

int loopCycleCounter = 0; //so LED reflecting button pressed can stay few loops longer ON for example

// Convert x,y coordinates to LED index
int XY(int x, int y)
{
    if (x < 0 || x >= MATRIX_WIDTH ||
        y < 0 || y >= MATRIX_HEIGHT)
        return -1;

    return y * MATRIX_WIDTH + x;
}

// Set an individual pixel
void setPixel(int x, int y, CRGB color)
{
    int index = XY(x, y);

    if (index >= 0)
        leds[index] = color;
}

void ButtonCallbackCar (int button, int state)
{
    int idx = (button==LEGORemote::LEFT) ? 0 : 1;
    switch(state)
    {
        case(LEGORemote::RELEASED):
            acc[idx] = 0;
            vel[idx] = 90;
            break;
        case(LEGORemote::UP):
            acc[idx] = +5;
            idx == 0 ? setPixel(0,2, CRGB::Red) : setPixel(2,3, CRGB::Red);
            break;
        case(LEGORemote::DOWN):
            acc[idx] = -5;
            idx == 0 ? setPixel(0,4, CRGB::Red) : setPixel(4,3, CRGB::Red);
            break;
        case(LEGORemote::STOP):
            acc[idx] = 0;
            vel[idx] = 90;
            idx == 0 ? setPixel(0,3, CRGB::Red) : setPixel(3,3, CRGB::Red);
            break;
    }
}

void setup()
{
  bool result;
  M5.begin();

  FastLED.addLeds<WS2812, LED_PIN, RGB>(leds, NUM_LEDS);
  FastLED.setBrightness(20);
  FastLED.clear();
  

  // Start RED pixel 
  delay(100);
  setPixel(0,0, 0xff0000);
  delay(100);
  FastLED.show();
  //Init BT
  Serial.begin(115200);
  BLEDevice::init ("");
  do {
    result = myLEGORemote.Init ();
    if (!result)
      delay(1000);
  } while (!result);
  
  servo1.attach(servoPin);  
  servo2.attach(servoPin2);  
  //servo2.attach(servoPin2, Servo::CHANNEL_NOT_ATTACHED, 45, 120);

  // Connected BT BLUE pixel
  delay(100);
  setPixel(0, 0, CRGB::Blue);
  drawControlerStatus();
  myLEGORemote.SetButtonCallback (ButtonCallbackCar);
  
}

void loop()
{
    delay(100);
    
    ////////////////////////////////////////
    //steer both servos with lego pad
    ////////////////////////////////////////
    for (int i=0; i<2; ++i) 
    {
        vel[i] += acc[i];
        if (vel[i] >  180) { vel[i] =  180; }
        if (vel[i] < 0) { vel[i] = 0; }

    }
    servo1.write(vel[0]);
    servo2.write(vel[1]);

    // refresh LEDs to default after some number of loop cycles to not do it every cycle
    if(loopCycleCounter > 7) {
        drawControlerStatus();
    }
    loopCycleCounter++;

    //printDebugInfo(vel, acc);
    
} 

void drawControlerStatus()
{
    // 0 0 1 2 3 4
    // 1 X     
    // 2 x      
    // 3 X   X X X
    // 4 X      
    setPixel(0,2, CRGB::Green); //L UP
    setPixel(0,3, CRGB::Green); //L STOP
    setPixel(0,4, CRGB::Green); //L DN
    setPixel(2,3, CRGB::Green); //R UP
    setPixel(3,3, CRGB::Green); //R STOP
    setPixel(4,3, CRGB::Green); //R DN
    loopCycleCounter = 0;
    FastLED.show();
}

void printDebugInfo(int vel[2], int acc[2])
{
    Serial.print("Vel0:");
    Serial.print(vel[0]);
    Serial.print(" Acc0:");
    Serial.println(acc[0]);

    Serial.print("Vel1:");
    Serial.print(vel[1]);
    Serial.print(" Acc1:");
    Serial.println(acc[1]);
}