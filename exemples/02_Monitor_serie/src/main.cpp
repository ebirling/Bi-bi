/*
license: MIT License
version: 1.0.0
created: 2024-06-01
by: Ydago
Le programme permet d'affiche juste bonjour sur le moniteur serie.
Toutes les cartes sont compatibles avec ce programme.
 Ne pas oublier de mettre la vitesse du moniteur serie à 115200 bauds, dans le fichier platformio.ini, 
 il faut ajouter:  monitor_speed = 115200
Visualiser avec coolterm ( https://freeware.the-meiers.org/) ou avec le moniteur serie de PlatformIO.
Ouvrir le logiciel ->connection -> option -> port série -> choisir le port de la carte -> vitesse 115200
   bauds -> OK
   cliquer sur le bouton "connect" pour visualiser le message sur le moniteur serie.
Et Disconnect pour fermer la connexion.
Clear pour effacer le moniteur serie.
*/

#include <Arduino.h>
void setup() {
  // Initialise la communication à 115200 bauds
  Serial.begin(115200);
  delay(1000); // Attendre un peu pour que la communication série soit prête
  // Affiche le message une seule fois au démarrage
  Serial.println("Bonjour le monde !");
  Serial.println("bonjour INPP Lubumbashi!");
}

void loop() {
  Serial.println("Bonjour le monde !");
  Serial.println("bonjour INPP Lubumbashi!");
  delay(2000); // Attendre 1 seconde avant d'envoyer le message suivant
}