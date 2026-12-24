/*
license: MIT License
version: 1.0.0
created: 2024-06-01
by: Ydago

Pour ce programme, il faut se référer a la documentation "Pratique du microcontrôleur" Bi@bi ( Tableau GPIO) page 7, pour savoir comment connecter les qui peuvent être connectés sur les broches GPIO de la carte.
etre utilisées en input,  en output , en pullup , en pull-down ou encore en pwm 
pour notre exemple, nous allons utiliser la broche GPIO 13 pour connecter un bouton poussoir.
En connectant un fil entre la broche GPIO 13 et le GND, on peut lire l'état du bouton (appuyé ou relâché) en utilisant la fonction digitalRead(). 
*/


#include <Arduino.h>

#define LED_PIN 13 // Broche du bouton (ex: D2 sur Arduino, GPIO 4 sur ESP32)

void setup() {
  Serial.begin(115200);
  
  // Active la résistance interne : HIGH au repos, LOW quand on appuie
  pinMode(LED_PIN, INPUT_PULLUP);
}

void loop() {
  int etat = digitalRead(LED_PIN);

  if (etat == LOW) {
    Serial.println("Bouton : APPUYE");
  } else {
    Serial.println("Bouton : RELACHE");
  }

  delay(200); // Évite de saturer le moniteur série
}