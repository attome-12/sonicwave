#include <Arduino.h>

void initSerial()
{
  Serial.begin(115200);
  while (!Serial) {
    delay(100);
  }

  // Wait for init sync
  if (Serial.available() > 0) {
    // Lit la chaîne de caractères jusqu'à un retour à la ligne
    String receivedString = Serial.readStringUntil('\n');
    receivedString.trim(); // Nettoie les espaces/retours chariot

    if (receivedString == "DRUM_SYNC") {
      Serial.println("DRUM_SYNC_ACK");
    } else {
      Serial.println("DRUM_SYNC_NACK");
    }
  }

  if (Serial.available() > 0) {
    String receivedString = Serial.readStringUntil('\n');
    receivedString.trim();

    // Répond au PC
    digitalWrite(LED_BUILTIN, LOW); // Allume la LED
    Serial.print("[LinkPC] ");
    Serial.println(receivedString);
    delay(100); // Attente
    digitalWrite(LED_BUILTIN, HIGH); // Éteint la LED
  }
}

void initPeripherals()
{
  // Initialisation des périphériques (LED, boutons, etc.)
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);
}

String serialReadString()
{
  // Vérifie si des données sont disponibles sur le port série
  if (Serial.available() > 0) {
    // Lit la chaîne de caractères jusqu'à un retour à la ligne
    String receivedString = Serial.readStringUntil('\n');
    receivedString.trim(); // Nettoie les espaces/retours chariot

    return receivedString;
  }
  
  return "";
}

void pollSerial()
{
  // Vérifie si des données sont disponibles sur le port série
  if (Serial.available() > 0) {
    // Lit la chaîne de caractères jusqu'à un retour à la ligne
    String receivedString = Serial.readStringUntil('\n');
    receivedString.trim(); // Nettoie les espaces/retours chariot

    // Répond au PC
    digitalWrite(LED_BUILTIN, LOW); // Allume la LED
    Serial.print("[LinkPC] ");
    Serial.println(receivedString);
    delay(100); // Attente
    digitalWrite(LED_BUILTIN, HIGH); // Éteint la LED
  }
}

void setup() {
  initSerial();
  initPeripherals();
}

void loop() {
  pollSerial();

}