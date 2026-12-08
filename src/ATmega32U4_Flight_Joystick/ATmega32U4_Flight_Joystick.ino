/*
  FlightJoystick.ino - Flight Joystick with 6 axis and LED indicator
  Created by [高浚曦Lucas_Gao], [2026/12/8/finished].
  This code reads analog inputs from a joystick, applies low-pass filtering,
  and sends the processed values to a virtual joystick using the Joystick library.
  It also controls an LED indicator using the FastLED library.
  You can use this code in game controllers, flight simulators, or any application that requires joystick input.
  But the 3dmodel is for the Flight Joystick, you can use the code in your joystick projects.
  This project and code is only for personal use and educational purposes. Commercial use is prohibited without permission.
*/
#include <Arduino.h>
#include <Joystick.h>
#include <FastLED.h>

#define RGBLed A6
#define NUM_LEDS 2
#define analogpinY A5
#define analogpinX A4
#define analogpinZ A3
#define analogpinRY A0
#define analogpinRZ A1
#define analogpinRX A2
#define buttonPin 12

unsigned long lastUpdateTime  = 0;        // 上次更新的时间(打印串口XYZ数值)
unsigned long LEDupdateTime = 100;        // LED更新间隔，单位为毫秒
unsigned long lastLEDUpdateTime = 0;      // 上次更新LED的时间
unsigned long lastTime;                   // 上次采样的时间

int rawValY;                               // 原始值
int rawValX;                               // 原始值
int rawValZ;                               // 原始值
int rawValRY;                              // 原始值
int rawValRZ;                              // 原始值
int rawValRX;                              // 原始值
float afterValY;                          // 滤波后的值
float afterValX;                          // 滤波后的值
float afterValZ;                          // 滤波后的值
float afterValRY;                         // 滤波后的值
float afterValRZ;                         // 滤波后的值
float afterValRX;                         // 滤波后的值

const float ALPHA = 0.15;                 // 滤波系数，取值范围为0到1
const unsigned long sampleGap = 10;       // 采样间隔，单位为毫秒
const int Y_MIN = 10;                     // 定义Y轴的最小值
const int Y_MAX = 1000;                   // 定义Y轴的最大值
const int X_MIN = 0;                      // 定义X轴的最小值
const int X_MAX = 1023;                   // 定义X轴的最大值
const int Z_MIN = 0;                      // 定义Z轴的最小值
const int Z_MAX = 1023;                   // 定义Z轴的最大值
const int RY_MIN = 0;                     // 定义RY轴的最小值
const int RY_MAX = 1023;                  // 定义RY轴的最大值
const int RZ_MIN = 0;                     // 定义RZ轴的最小值
const int RZ_MAX = 1023;                  // 定义RZ轴的最大值
const int RX_MIN = 0;                     // 定义RX轴的最小值
const int RX_MAX = 1023;                  // 定义RX轴的最大值

CRGB leds[NUM_LEDS];                      // 定义LED数组

// 一共 6 轴：X Y Z Rx Ry Rz
Joystick_ Yoke(JOYSTICK_DEFAULT_REPORT_ID,
  JOYSTICK_TYPE_JOYSTICK,
  1, 0,
  true, true, true,
  true, true, true);

  void setup()
  {
    Serial.begin(115200);
    Yoke.begin();        // 初始化摇杆
    FastLED.addLeds<WS2812B, RGBLed, GRB>(leds, NUM_LEDS);
    FastLED.setBrightness(25);  // 设置LED亮度为25
    FastLED.clear();
    
    rawValY = 0;             // 初始化原始值
    afterValY = 0;           // 初始化滤波后的值
    rawValX = 0;             // 初始化原始值
    afterValX = 0;           // 初始化滤波后的值
    rawValZ = 0;             // 初始化原始值
    afterValZ = 0;           // 初始化滤波后的值
    rawValRY = 0;            // 初始化原始值
    afterValRY = 0;          // 初始化滤波后的值
    rawValRZ = 0;            // 初始化原始值
    afterValRZ = 0;          // 初始化滤波后的值
    rawValRX = 0;            // 初始化原始值
    afterValRX = 0;          // 初始化滤波后的值
    lastTime = 0;            // 初始化上次采样的时间 
  }

  void loop()
  {
    unsigned long now = millis();

    if (now - lastTime >= sampleGap)
    {
      lastTime = now;
      
      rawValY = analogRead(analogpinY);   // 读取Y轴的模拟输入值
      rawValX = analogRead(analogpinX);   // 读取X轴的模拟输入值
      rawValZ = analogRead(analogpinZ);   // 读取Z轴的模拟输入值
      rawValRY = analogRead(analogpinRY); // 读取RY轴的模拟输入值
      rawValRZ = analogRead(analogpinRZ); // 读取RZ轴的模拟输入值
      rawValRX = analogRead(analogpinRX); // 读取RX轴的模拟输入值

      afterValX = afterValX + ALPHA * (rawValX - afterValX);          // 应用低通滤波器
      afterValY = afterValY + ALPHA * (rawValY - afterValY);          // 跟上边一样
      afterValZ = afterValZ + ALPHA * (rawValZ - afterValZ);          // 跟上边一样
      afterValRY = afterValRY + ALPHA * (rawValRY - afterValRY);      // 跟上边一样
      afterValRZ = afterValRZ + ALPHA * (rawValRZ - afterValRZ);      // 跟上边一样
      afterValRX = afterValRX + ALPHA * (rawValRX - afterValRX);      // 跟上边一样

      int outValY = (int)afterValY;
      int outValZ = (int)afterValZ;
      int outValX = (int)afterValX;
      int outValRY = (int)afterValRY;
      int outValRZ = (int)afterValRZ;
      int outValRX = (int)afterValRX;

      outValY = constrain(outValY, Y_MIN, Y_MAX);                     // 将滤波后的值限制在指定范围内
      outValX = constrain(outValX, X_MIN, X_MAX);
      outValZ = constrain(outValZ, Z_MIN, Z_MAX);
      outValRY = constrain(outValRY, RY_MIN, RY_MAX);
      outValRZ = constrain(outValRZ, RZ_MIN, RZ_MAX);
      outValRX = constrain(outValRX, RX_MIN, RX_MAX);

      Yoke.setYAxis(outValY);         // 设置Y轴值
      Yoke.setXAxis(outValX);         // 设置X轴值
      Yoke.setZAxis(outValZ);         // 设置Z轴值
      Yoke.setRxAxis(outValRX);       // 设置RX轴值
      Yoke.setRyAxis(outValRY);       // 设置RY轴值
      Yoke.setRzAxis(outValRZ);       // 设置RZ轴值

      Yoke.sendState();                 // 发送摇杆状态

      if (outValY > 440 - 30 && outValY < 440 + 30)
      {
      leds[0] = CRGB(100, 160, 200);            // 如果Y轴值在指定范围内，设置LED为冰蓝色
      }
      else
      {
      leds[0] = CRGB(215, 105, 12);               // 否则，设置LED为暖橙色
      }
    
      if (outValX > 512 - 20 && outValX < 512 + 20)
      {
      leds[1] = CRGB(100, 160, 200);            // 如果X轴值在指定范围内，设置LED为冰蓝色
      }
      else
      {
      leds[1] = CRGB(215, 105, 12);               // 否则，设置LED为暖橙色
      }

      if (millis() - lastUpdateTime >= 300)   // 每100毫秒打印一次滤波后的值
      {
        lastUpdateTime = millis();
        Serial.print("AxisY: ");        //打印滤波后的Y轴值
        Serial.print(outValY);
        Serial.print(" AxisX: ");       //打印滤波后的X轴值
        Serial.print(outValX);
        Serial.print(" AxisZ: ");       //打印滤波后的Z轴值
        Serial.println(outValZ);
        Serial.print("AxisRY: ");       //打印滤波后的RY轴值
        Serial.print(outValRY);
        Serial.print(" AxisRZ: ");      //打印滤波后的RZ轴值
        Serial.print(outValRZ);
        Serial.print(" AxisRX: ");      //打印滤波后的RX轴值
        Serial.println(outValRX);
      }
    }


    if (millis() - lastLEDUpdateTime >= LEDupdateTime)    // 检查是否需要更新LED
    {
      lastLEDUpdateTime = millis();
      FastLED.show();
    }
  }

