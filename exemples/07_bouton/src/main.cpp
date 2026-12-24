#include <Arduino.h>
#include <FastLED.h>
#include "biabi_pins.h"

CRGB leds[BIABI_WS2812_COUNT];

// Couleur unique utilisée pour le défilement
const CRGB COULEUR_ACTIVE = CRGB(255, 65, 0);

int ledActive = 0;               // Index de la LED allumée (0, 1 ou 2)
int dernierEtatBouton = HIGH;    // État précédent du bouton
unsigned long dernierAppui = 0;  // Pour l'anti-rebond
const unsigned long DELAI_REBOND = 200; // 200 ms

void afficherLedUnique(int index) {
  for (int i = 0; i < BIABI_WS2812_COUNT; i++) {
    leds[i] = (i == index) ? COULEUR_ACTIVE : CRGB::Black;
  }
  FastLED.show();
}

void setup() {
  Serial.begin(115200);
  Serial.println("Changement de LED par bouton (GPIO 0) avec anti-rebond");

  pinMode(BIABI_BTN_PIN, INPUT_PULLUP);

  FastLED.addLeds<WS2812B, BIABI_WS2812_PIN, GRB>(leds, BIABI_WS2812_COUNT);
  FastLED.setBrightness(40);

  // Allumer la première LED (index 0) au démarrage
  afficherLedUnique(ledActive);
  Serial.print("LED active : ");
  Serial.println(ledActive);
}

void loop() {
  int etatActuel = digitalRead(BIABI_BTN_PIN);

  // Détection d'un appui (passage de HIGH à LOW) avec anti-rebond
  if (etatActuel == LOW && dernierEtatBouton == HIGH) {
    if (millis() - dernierAppui > DELAI_REBOND) {
      dernierAppui = millis();

      // Passer à la LED suivante : 0 -> 1 -> 2 -> 0
      ledActive = (ledActive + 1) % BIABI_WS2812_COUNT;
      afficherLedUnique(ledActive);

      Serial.print("Appui detecte -> LED active : ");
      Serial.println(ledActive);
    }
  }

  dernierEtatBouton = etatActuel;
}

