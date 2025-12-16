## Materiali utilizzati

- ESP32 Dev Module / ESP32 DevKit V1
- Striscia LED RGB indirizzabile **WS2812B** (144 LED)
- Buzzer attivo/passivo
- Alimentatore 5V (adeguato alla striscia LED)
- Cavi jumper
- Rete Wi-Fi

---

## Collegamenti hardware

### 🔌 Striscia LED WS2812B
- **DIN** → GPIO **5** (ESP32)
- **VCC** → 5V (alimentazione esterna consigliata)
- **GND** → GND (in comune con ESP32)

> Nota: per strisce lunghe è consigliato alimentarle con un alimentatore esterno
> e collegare il GND in comune con l’ESP32.

---

### 🔊 Buzzer
- **Pin positivo (+)** → GPIO **15**
- **Pin negativo (−)** → GND

---

## Pin utilizzati sull’ESP32

| Funzione        | GPIO |
|-----------------|------|
| Striscia LED    | 5    |
| Buzzer          | 15   |

---

## Funzionamento

L’ESP32 si connette alla rete Wi-Fi e avvia un server HTTP REST.
Un’app mobile (sviluppata con Thunkable) invia richieste HTTP per:

- Accendere/spegnere l’animazione LED
- Selezionare una canzone riprodotta dal buzzer

Le animazioni LED sono sincronizzate con la musica quando entrambe sono attive.

---

## API REST principali

- `PUT /esp32/led`  
  Corpo: `0` (off) / `1` (on)

- `PUT /esp32/buzzer/canzone`  
  Corpo:
  - `1` → Jingle Bells  
  - `2` → Santa Claus Is Coming To Town  
  - `3` → We Wish You a Merry Christmas  

---
