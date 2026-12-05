#include <Arduino.h>
#include <Joystick.h>
#include <FastLED.h>

#define RGBLed 25
#define NUM_LEDS 2
#define analogpinZ A3
#define analogpinX A4
#define analogpinY A5

// 新增三个轴引脚，你自己改成你实际接线
#define analogpinRx A0
#define analogpinRy A1
#define analogpinRz A2

#define buttonPin 12

CRGB leds[NUM_LEDS];

// 一共 6 轴：X Y Z Rx Ry Rz
Joystick_ Yoke(JOYSTICK_DEFAULT_REPORT_ID,
  JOYSTICK_TYPE_JOYSTICK,
  1, 0,
  true, true, true,
  true, true, true);

// ===== 校准区间，新增 Rx Ry Rz =====
const int X_MIN = 0, X_MAX = 1023;
const int Y_MIN = 135, Y_MAX = 848;
const int Z_MIN = 0, Z_MAX = 1023;

const int RX_MIN = 0, RX_MAX = 1023;
const int RY_MIN = 0, RY_MAX = 1023;
const int RZ_MIN = 0, RZ_MAX = 1023;

const float ALPHA = 0.08;
const int DEAD_PERCENT = 2;

// 滤波状态
float sX = 512, sY = 512, sZ = 512;
float sRx = 512, sRy = 512, sRz = 512;

// 观测极值
int obsXMin = 1023, obsXMax = 0;
int obsYMin = 1023, obsYMax = 0;
int obsZMin = 1023, obsZMax = 0;
int obsRxMin = 1023, obsRxMax = 0;
int obsRyMin = 1023, obsRyMax = 0;
int obsRzMin = 1023, obsRzMax = 0;

unsigned long lastUpdate = 0;
unsigned long lastPrint  = 0;

void setup()
{
  Yoke.begin();
  delay(500);

  Serial.begin(115200);

  FastLED.addLeds<WS2812B, RGBLed, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(60);
  FastLED.clear();
  FastLED.show();

  pinMode(buttonPin, INPUT_PULLUP);

  Yoke.setXAxisRange(X_MIN, X_MAX);
  Yoke.setYAxisRange(Y_MIN, Y_MAX);
  Yoke.setZAxisRange(Z_MIN, Z_MAX);
  Yoke.setRxAxisRange(RX_MIN, RX_MAX);
  Yoke.setRyAxisRange(RY_MIN, RY_MAX);
  Yoke.setRzAxisRange(RZ_MIN, RZ_MAX);

  sX = constrain(analogRead(analogpinX), X_MIN, X_MAX);
  sY = constrain(analogRead(analogpinY), Y_MIN, Y_MAX);
  sZ = constrain(analogRead(analogpinZ), Z_MIN, Z_MAX);
  sRx = constrain(analogRead(analogpinRx), RX_MIN, RX_MAX);
  sRy = constrain(analogRead(analogpinRy), RY_MIN, RY_MAX);
  sRz = constrain(analogRead(analogpinRz), RZ_MIN, RZ_MAX);
}

void loop()
{
  if (millis() - lastUpdate < 8) return;
  lastUpdate = millis();

  int rawX  = constrain(analogRead(analogpinX), X_MIN, X_MAX);
  int rawY  = constrain(analogRead(analogpinY), Y_MIN, Y_MAX);
  int rawZ  = constrain(analogRead(analogpinZ), Z_MIN, Z_MAX);
  int rawRx = constrain(analogRead(analogpinRx), RX_MIN, RX_MAX);
  int rawRy = constrain(analogRead(analogpinRy), RY_MIN, RY_MAX);
  int rawRz = constrain(analogRead(analogpinRz), RZ_MIN, RZ_MAX);

  // 低通滤波
  sX  += (rawX  - sX)  * ALPHA;
  sY  += (rawY  - sY)  * ALPHA;
  sZ  += (rawZ  - sZ)  * ALPHA;
  sRx += (rawRx - sRx) * ALPHA;
  sRy += (rawRy - sRy) * ALPHA;
  sRz += (rawRz - sRz) * ALPHA;

  int outX  = (int)sX;
  int outY  = (int)sY;
  int outZ  = (int)sZ;
  int outRx = (int)sRx;
  int outRy = (int)sRy;
  int outRz = (int)sRz;

  // 死区函数，抽成小函数方便复用
  auto applyDeadzone = [&](int &val, int minV, int maxV) {
    if (DEAD_PERCENT <= 0) return;
    int mid = (minV + maxV) / 2;
    int halfDead = (maxV - minV) * DEAD_PERCENT / 100 / 2;
    if (abs(val - mid) < halfDead) val = mid;
  };
  applyDeadzone(outX, X_MIN, X_MAX);
  applyDeadzone(outY, Y_MIN, Y_MAX);
  applyDeadzone(outZ, Z_MIN, Z_MAX);
  applyDeadzone(outRx, RX_MIN, RX_MAX);
  applyDeadzone(outRy, RY_MIN, RY_MAX);
  applyDeadzone(outRz, RZ_MIN, RZ_MAX);

  // 输出给摇杆
  Yoke.setXAxis(outX);
  Yoke.setYAxis(outY);
  Yoke.setZAxis(outZ);
  Yoke.setRxAxis(outRx);
  Yoke.setRyAxis(outRy);
  Yoke.setRzAxis(outRz);
  Yoke.setButton(0, !digitalRead(buttonPin));

  // 更新极值
  obsXMin  = min(obsXMin, rawX);
  obsXMax  = max(obsXMax, rawX);
  obsYMin  = min(obsYMin, rawY);
  obsYMax  = max(obsYMax, rawY);
  obsZMin  = min(obsZMin, rawZ);
  obsZMax  = max(obsZMax, rawZ);
  obsRxMin = min(obsRxMin, rawRx);
  obsRxMax = max(obsRxMax, rawRx);
  obsRyMin = min(obsRyMin, rawRy);
  obsRyMax = max(obsRyMax, rawRy);
  obsRzMin = min(obsRzMin, rawRz);
  obsRzMax = max(obsRzMax, rawRz);

  // 串口打印
  if (millis() - lastPrint >= 500)
  {
    lastPrint = millis();
    Serial.print("X:"); Serial.print(rawX);
    Serial.print(" Y:"); Serial.print(rawY);
    Serial.print(" Z:"); Serial.print(rawZ);
    Serial.print(" Rx:"); Serial.print(rawRx);
    Serial.print(" Ry:"); Serial.print(rawRy);
    Serial.print(" Rz:"); Serial.println(rawRz);
  }

  // 原来的 LED 逻辑没变，后面可以自己再加轴对应的指示灯
  int midX = (X_MIN + X_MAX) / 2, midZ = (Z_MIN + Z_MAX) / 2;
  leds[0] = (abs(outZ - midZ) < (Z_MAX - Z_MIN) / 20) ? CRGB(255, 190, 120) : CRGB(255, 0, 0);
  leds[1] = (abs(outX - midX) < (X_MAX - X_MIN) / 20) ? CRGB(255, 190, 120) : CRGB(255, 0, 0);
  FastLED.show();
}
