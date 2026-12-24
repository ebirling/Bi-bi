/*
license: MIT License
version: 1.0.0
created: 2024-06-01
by: Ydago
Ce programme permet de faire fonctionner les leds tricolores (rouge, orange, vert) de la carte Bi@bi comme un feu de circulation.
connectées aux broches GPIO de la carte.( 12)
Ce sont des LEDs WS2812B (RGB) adressables individuellement, et la bibliothèque FastLED est utilisée pour les contrôler.
*/

#include <Arduino.h>
#include <FastLED.h>
#include "biabi_pins.h"

CRGB leds[BIABI_WS2812_COUNT];

// Attribution des 3 LEDs (inverse 0 et 2 si tes LEDs sont montées dans l'autre sens)
const int LED_ROUGE  = 0;
const int LED_ORANGE = 1;
const int LED_VERT   = 2;

void afficherFeu(bool rouge, bool orange, bool vert) {
  leds[LED_ROUGE]  = rouge  ? CRGB::Red    : CRGB::Black;
  leds[LED_ORANGE] = orange ? CRGB(255, 65, 0) : CRGB::Black;
  leds[LED_VERT]   = vert   ? CRGB::Green  : CRGB::Black;
  FastLED.show();
}

void setup() {
  Serial.begin(115200);
  Serial.println("Demarrage : Feu tricolore sur carte Bi@bi");

  FastLED.addLeds<WS2812B, BIABI_WS2812_PIN, GRB>(leds, BIABI_WS2812_COUNT);
  FastLED.setBrightness(40);

  // Tout éteindre au démarrage
  afficherFeu(false, false, false);
}

void loop() {
  // 1. Feu VERT (3 secondes)
  afficherFeu(false, false, true);
  delay(3000);
  afficherFeu(false, true, false);
  delay(1500);
  // 3. Feu ROUGE (3 secondes)
  afficherFeu(true, false, false);
  delay(3000);
}
