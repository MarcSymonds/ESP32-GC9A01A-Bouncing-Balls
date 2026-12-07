#include "SPI.h"
#include "Adafruit_GFX.h"
#include "Adafruit_GC9A01A.h"

#include "Playground.h"

unsigned long currentTime;
unsigned long lastTime;
float deltaTime;

#define TFT_DC 9
#define TFT_CS 10

Adafruit_GC9A01A tft(TFT_CS, TFT_DC);

Playground playground(&tft);


void setup() {
  Serial.begin(115200);

  randomSeed(analogRead(0));

  tft.begin(80000000);

  lastTime = micros();

  playground.createSomeBalls(25);

  Serial.print("Count: ");
  Serial.println(playground.ballCount());
}

void loop() {
  currentTime = micros();

  if (currentTime < lastTime) {
    currentTime += ((unsigned long)0xffff - lastTime);
    lastTime = 0;
  }

  deltaTime = (float)(currentTime - lastTime) / 1000000.0f;

  lastTime = currentTime;

  playground.update(deltaTime);
  playground.draw();
}
