
/*
- Progetto: Controllo relè lanterna campana di vetro con Arduino Uno e RTC DS3231
- Autore: Corrado Campobasso
- Data aggiornamento: 01/12/2026
- Fasce orarie: 06:00 - 08:00 e 16:30 - 24:00 (relè normalmente aperto NO)
 */

#include <Wire.h>
#include <RTClib.h>

RTC_DS3231 rtc;

const int pinRele = 2;

// Nota: molti moduli relè sono "active LOW" (LOW = acceso, HIGH = spento).
// Se il tuo relè scatta al contrario, inverti RELE_ACCESO e RELE_SPENTO.
const uint8_t RELE_ACCESO = HIGH;
const uint8_t RELE_SPENTO = LOW;

void setup() {
  Serial.begin(9600);

  pinMode(pinRele, OUTPUT);
  digitalWrite(pinRele, RELE_SPENTO);

  if (!rtc.begin()) {
    Serial.println("Modulo RTC non trovato! Controlla VCC, GND, SDA (A4) e SCL (A5).");
    while (1);
  }

  // Decommenta SOLO al primo caricamento per sincronizzare l'ora con il PC,
  // poi ricommenta con "//" e ricarica lo sketch.
  // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
}

void loop() {
  DateTime now = rtc.now();
  int minutiCorrenti = (now.hour() * 60) + now.minute();

  // Fascia 1: 06:00 - 08:00
  int accensione1 = (6 * 60) + 0;     // 360 min
  int spegnimento1 = (8 * 60) + 0;    // 480 min

  // Fascia 2: 16:30 - 24:00 (spegnimento a mezzanotte esatta)
  int accensione2 = (16 * 60) + 30;   // 990 min
  int spegnimento2 = 24 * 60;         // 1440 min

  bool fasciaMattina = (minutiCorrenti >= accensione1 && minutiCorrenti < spegnimento1);
  bool fasciaSera    = (minutiCorrenti >= accensione2 && minutiCorrenti < spegnimento2);

  if (fasciaMattina || fasciaSera) {
    digitalWrite(pinRele, RELE_ACCESO);
    Serial.print("Rele ATTIVO - ");
  } else {
    digitalWrite(pinRele, RELE_SPENTO);
    Serial.print("Rele SPENTO - ");
  }

  Serial.print("Ora: ");
  if (now.hour() < 10) Serial.print('0');
  Serial.print(now.hour());
  Serial.print(':');
  if (now.minute() < 10) Serial.print('0');
  Serial.print(now.minute());
  Serial.print(':');
  if (now.second() < 10) Serial.print('0');
  Serial.println(now.second());

  delay(1000);
}
