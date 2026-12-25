// Parking intelligent - Arduino UNO
// Capteurs actifs à l'état bas : 0 = voiture détectée, 1 = rien
// LCD 16x2 (LM016L) en mode 4 bits, servo pour la barrière d'entrée

#include <LiquidCrystal.h>
#include <Servo.h>

// Broches
const int CAPT_ENTREE = 2;
const int CAPT_SORTIE = 3;
const int PIN_SERVO   = 9;
const int LED_VERTE   = 6;
const int LED_ROUGE   = 7;

// LCD : RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 10, 8, 5, 4);
Servo barriere;

const int PLACES_MAX = 6;
int places = PLACES_MAX;

bool barriereOuverte = false;
unsigned long debutFermeture = 0;
bool fermetureEnCours = false;

int precEntree;
int precSortie;

void afficher() {
  lcd.clear();
  if (places == 0) {
    lcd.setCursor(0, 0);
    lcd.print("PARKING COMPLET");
    lcd.setCursor(0, 1);
    lcd.print("Places libres: 0");
  } else {
    lcd.setCursor(0, 0);
    lcd.print("BIENVENUE");
    lcd.setCursor(0, 1);
    lcd.print("Places libres:");
    lcd.print(places);
  }
  digitalWrite(LED_VERTE, places > 0 ? HIGH : LOW);
  digitalWrite(LED_ROUGE, places == 0 ? HIGH : LOW);
}

void setup() {
  pinMode(CAPT_ENTREE, INPUT);
  pinMode(CAPT_SORTIE, INPUT);
  pinMode(LED_VERTE, OUTPUT);
  pinMode(LED_ROUGE, OUTPUT);

  lcd.begin(16, 2);
  barriere.attach(PIN_SERVO, 1000, 2000);  // impulsions 1 ms à 2 ms (modèle Proteus)
  barriere.write(0);              // barrière fermée

  precEntree = digitalRead(CAPT_ENTREE);
  precSortie = digitalRead(CAPT_SORTIE);

  afficher();
}

void loop() {
  int entree = digitalRead(CAPT_ENTREE);
  int sortie = digitalRead(CAPT_SORTIE);

  // Voiture détectée à l'entrée (passage de 1 à 0)
  if (precEntree == HIGH && entree == LOW) {
    if (places > 0) {
      places--;
      barriere.write(90);         // barrière ouverte
      barriereOuverte = true;
      fermetureEnCours = false;
      afficher();
    }
  }

  // Voiture détectée à la sortie (passage de 1 à 0)
  if (precSortie == HIGH && sortie == LOW) {
    if (places < PLACES_MAX) {
      places++;
      afficher();
    }
  }

  // Fermeture de la barrière : la voiture a passé le capteur + 1 seconde
  if (barriereOuverte) {
    if (entree == HIGH) {
      if (!fermetureEnCours) {
        fermetureEnCours = true;
        debutFermeture = millis();
      } else if (millis() - debutFermeture > 1000) {
        barriere.write(0);        // barrière fermée
        barriereOuverte = false;
        fermetureEnCours = false;
      }
    } else {
      fermetureEnCours = false;
    }
  }

  precEntree = entree;
  precSortie = sortie;
}
