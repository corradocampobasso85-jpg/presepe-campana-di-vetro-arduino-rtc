# presepe-campana-di-vetro-arduino-rtc
Automazione oraria (06:00-08:00 e 16:30-24:00) per presepe in campana di vetro con Arduino Uno, modulo RTC DS3231 e relè.
# Automazione Presepe in Campana di Vetro con Arduino Uno e RTC DS3231

Controllo orario automatico tramite modulo **RTC DS3231** e **Arduino Uno** per gestire l'accensione e lo spegnimento del relè dedicato al presepe in campana di vetro, con monitoraggio su **Serial Monitor** a `9600` baud.

## Fasce orarie di funzionamento

Il programma calcola l'orario corrente in minuti dalla mezzanotte (`minutiCorrenti`) e attiva il relè (`RELE_ACCESO`) nelle seguenti fasce:

- **Mattina:** `06:00` – `08:00` (da minuto `360` a `480`)
- **Sera / Notte:** `16:30` – `24:00` (da minuto `990` a `1440`, spegnimento a mezzanotte esatta)

Fuori da queste fasce il relè rimane a riposo (`RELE_SPENTO`).

## Hardware utilizzato

- **Arduino Uno**
- **Modulo RTC DS3231** (orologio in tempo reale con batteria tampone su bus I2C)
- **Modulo relè** collegato al pin digitale `D2` (`pinRele = 2`)
- **Alimentazione / carico** del presepe in campana di vetro (contatto normalmente aperto `NO`)

## Collegamenti principali

- **RTC DS3231 → Arduino Uno (I2C):**
  - `SDA` → `A4`
  - `SCL` → `A5`
  - `VCC` e `GND` → alimentazione del modulo RTC
- **Modulo relè → Arduino Uno:**
  - Segnale di controllo → `Pin 2` (`pinRele`)
  - Alimentazione e massa del modulo relè secondo le specifiche della scheda

> **Nota sulla logica del relè:** molti moduli relè funzionano in logica inversa (*active LOW*, dove `LOW` attiva il relè e `HIGH` lo disattiva). Nel codice sono definite le costanti `RELE_ACCESO` e `RELE_SPENTO` così da poterle invertire facilmente se il tuo modulo scatta al contrario.

## Librerie richieste

Nell'IDE di Arduino assicurati di avere installate:
- `Wire.h` (inclusa di serie nell'IDE Arduino)
- `RTClib.h` (libreria RTClib di Adafruit)

## Sincronizzazione dell'orario RTC

Solo al **primo caricamento** (o se devi aggiornare l'ora del modulo DS3231), puoi decommentare temporaneamente dentro `setup()` la riga:

```cpp
rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
