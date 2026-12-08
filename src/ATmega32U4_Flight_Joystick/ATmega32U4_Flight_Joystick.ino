#include <Arduino.h>

void setup()
{
  Serial.begin(115200);
}

void loop()
{
  int ay = analogRead(A5);
  int ax = analogRead(A4);
  int az = analogRead(A3);
  Serial.print("A5:");
  Serial.print(ay);
  Serial.print(" A4:");
  Serial.print(ax);
  Serial.print(" A3:");
  Serial.println(az);
  delay(100);
}
