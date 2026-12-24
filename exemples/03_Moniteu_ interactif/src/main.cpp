/*
license: MIT License
version: 1.0.0
created: 2024-06-01
by: Ydago
Attention: baudrate = 115200 pour ce programme
ce programme premet d'interagir avec le moniteur serie pour allumer ou eteindre une LED connectée à la broche 12 de la carte ESP32.
Utiliser coolterm ( https://freeware.the-meiers.org/) ou avec le moniteur serie de PlatformIO pour envoyer les commandes suivantes :
  on     -> Allumer la LED
  off    -> Eteindre la LED
  etat   -> Lire l'etat de la LED et le temps actif
  aide   -> Reafficher le menu des commandes disponibles

*/

#include <Arduino.h>
#define LED_PIN 12

void afficherMenu() {
  Serial.println("\n=== MONITEUR INTERACTIF ===");
  Serial.println("Commandes disponibles :");
  Serial.println("  on     -> Allumer la LED");
  Serial.println("  off    -> Eteindre la LED");
  Serial.println("  etat   -> Lire l'etat de la LED et le temps actif");
  Serial.println("  aide   -> Reafficher ce menu");
  Serial.println("===========================");
}

void setup() {
  Serial.begin(115200); // 115200 recommandé pour ESP32 (fonctionne aussi sur Arduino)
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  delay(1000); // Laisse le temps au moniteur série de s'ouvrir
  afficherMenu();
}

void loop() {
  // Vérifie si l'utilisateur a envoyé une commande
  if (Serial.available() > 0) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();        // Supprime les espaces et retours à la ligne (\r, \n)
    cmd.toLowerCase(); // Rend la commande insensible aux majuscules

    if (cmd.length() == 0) return; // Ignore les envois vides

    Serial.print("> ");
    Serial.println(cmd);

    if (cmd == "on") {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("OK : LED allumee.");
    } 
    else if (cmd == "off") {
      digitalWrite(LED_PIN, LOW);
      Serial.println("OK : LED eteinte.");
    } 
    else if (cmd == "etat") {
      Serial.print("LED : ");
      Serial.println(digitalRead(LED_PIN) ? "ALLUMEE" : "ETEINTE");
      Serial.print("Temps depuis demarrage : ");
      Serial.print(millis() / 1000);
      Serial.println(" s");
    } 
    else if (cmd == "aide") {
      afficherMenu();
    } 
    else {
      Serial.println("Erreur : Commande inconnue. Tape 'aide'.");
    }
  }
}