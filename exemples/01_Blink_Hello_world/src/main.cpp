/*
license: MIT License
version: 1.0.0
created: 2024-06-01
by: Ydago
Le programme blink fonctionne bie avec les carte Bi@bi copyright Mai 2023
Pour les autres cartes, il faut  mettre une led sur la broche 12. 
*/

#include <Arduino.h>
#define LED_PIN 12

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(1000);
  digitalWrite(LED_PIN, LOW);
  delay(1000);
}