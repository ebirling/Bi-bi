/*
license: MIT License
version: 1.0.0
created: 2024-06-01
by: Ydago
*/

#include <Arduino.h>
#include <FastLED.h>
#include "biabi_pins.h"

CRGB leds[BIABI_WS2812_COUNT];

void setAllLeds(CRGB color) {
  for (int i = 0; i < BIABI_WS2812_COUNT; i++) {
    leds[i] = color;
  }
  FastLED.show();
}

void setup() {
  Serial.begin(115200);
  Serial.println("Demarrage exemple 02 : Blink 3x WS2812B sur carte Bi@bi");

  // Initialisation des 3 LEDs WS2812B (ordre des couleurs GRB standard)
  FastLED.addLeds<WS2812B, BIABI_WS2812_PIN, GRB>(leds, BIABI_WS2812_COUNT);

  // Luminosite moderee (0 a 255) pour le confort visuel
  FastLED.setBrightness(40);

  // Eteindre toutes les LEDs au demarrage
  setAllLeds(CRGB::Black);
}

void loop() {
  setAllLeds(CRGB::Red);
  delay(500);
  setAllLeds(CRGB::Blue);
  delay(500);
  setAllLeds(CRGB::Black);
  delay(500);
}
