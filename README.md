# ESP32LEDMatrix - Privatna biblioteka

Privatna biblioteka za upravljanje LED matricama s ESP32 mikrokontrolerima. Podržava statični i scroll tekst, serpentin mapping za više panela, blinkanje, animacije i timer prikaz.

## Značajke

- 🎯 **Jednostavan API** - Jedan poziv funkcije za prikaz teksta
- 📜 **Scroll tekst** - Animirani scroll tekst s podesivom brzinom
- 📍 **Statični prikaz** - Fiksni prikaz teksta s opcijom blinkanja
- 🔄 **Serpentin mapping** - Podrška za više povezanih panela
- ⏱️ **Timer prikaz** - Ugrađena funkcija za prikaz vremena
- 🎨 **Podesive boje** - RGB kontrola boja teksta
- 💡 **Kontrola svjetline** - Podesiva svetlina displeja

## Kompatibilnost

- **Platforme**: ESP32 (sve varijante)
- **LED trake**: NeoPixel/WS2812B/SK6812
- **IDE**: PlatformIO, Arduino IDE
- **Framework**: Arduino

## Korištenje u projektu

### Lokalno u PlatformIO projektu

Kopiraj `lib/ESP32LEDMatrix` direktorij u tvoj PlatformIO projekt i dodaj u `platformio.ini`:

```ini
lib_deps = 
    adafruit/Adafruit NeoPixel@^1.15.1
```

## Konfiguracija matrice

Prije uključivanja biblioteke definirajte konfiguraciju vaše matrice:

```cpp
// Konfiguracija panela
#define PANEL_WIDTH 16      // Širina jednog panela
#define PANEL_HEIGHT 16     // Visina jednog panela
#define PANELS_X 4          // Broj panela horizontalno
#define PANELS_Y 1          // Broj panela vertikalno
#define FLIP_Y 1            // Invertiraj Y os (0 ili 1)

#include "ESP32LEDMatrix.h"
```

## Osnovano korištenje

```cpp
#include "ESP32LEDMatrix.h"

#define LED_PIN 21
#define NUM_PIXELS (64 * 16)  // 4 panela od 16x16

ESP32LEDMatrix matrix(LED_PIN, NUM_PIXELS);

void setup() {
    matrix.begin();
    
    // Prikaz statičnog teksta
    matrix.showText("Hello!", false, 255, 0, 0);  // Crveni tekst
    
    delay(2000);
    
    // Prikaz scroll teksta  
    matrix.showText("Hello World!", true, 0, 255, 0);  // Zeleni scroll
}

void loop() {
    matrix.loop();  // Potrebno za animacije
}
```

## Napredne funkcije

### Timer prikaz

```cpp
void loop() {
    matrix.showTimer(millis(), 0, 255, 0);  // Zeleni timer
    matrix.loop();
}
```

### Blinkanje

```cpp
void setup() {
    matrix.begin();
    matrix.showText("ALARM", false, 255, 0, 0);
    matrix.setBlink(true, 500);  // Blinkaj svakih 500ms
}
```

### Podesavanje brzine scrolla

```cpp
matrix.setScrollSpeed(100);  // Sporiji scroll (100ms pauze)
matrix.showText("Slow scroll", true, 255, 255, 255);
```

### Promjena boje i svjetline

```cpp
matrix.setTextColor(255, 128, 0);  // Narančasta boja
matrix.setBrightness(128);         // 50% svjetlina
```

## API Reference

### Konstruktor

```cpp
ESP32LEDMatrix(uint8_t pin, uint16_t numPixels, 
               neoPixelType pixelType = NEO_GRB + NEO_KHZ800, 
               uint8_t brightness = 50)
```

### Glavne metode

| Metoda | Opis |
|--------|------|
| `begin()` | Inicijalizacija matrice |
| `showText(text, scroll, r, g, b, scale)` | Prikaz teksta |
| `showTimer(ms, r, g, b)` | Prikaz vremena |
| `loop()` | Update animacija (pozivaj u main loop) |
| `clear()` | Čišćenje matrice |
| `setBrightness(brightness)` | Postavka svjetline (0-255) |
| `setTextColor(r, g, b)` | Postavka boje teksta |
| `setScrollSpeed(delayMs)` | Brzina scrolla |
| `setBlink(enable, intervalMs)` | Omogući blinkanje |

## Primjeri konfiguracija

### Jedan 16x16 panel
```cpp
#define PANEL_WIDTH 16
#define PANEL_HEIGHT 16  
#define PANELS_X 1
#define PANELS_Y 1
```

### Četiri panela u redu (64x16)
```cpp
#define PANEL_WIDTH 16
#define PANEL_HEIGHT 16
#define PANELS_X 4
#define PANELS_Y 1
```

### 2x2 panela (32x32)
```cpp
#define PANEL_WIDTH 16
#define PANEL_HEIGHT 16
#define PANELS_X 2
#define PANELS_Y 2
```

## Troubleshooting

**Problem**: Tekst se ne prikazuje
- Provjerite jesu li definirane konfiguracije matrice
- Provjerite spoj LED trake na ESP32
- Provjerite napajanje LED trake

**Problem**: Pogrešan mapping piksela
- Provjerite `FLIP_Y` postavku (0 ili 1)
- Provjerite broj panela (`PANELS_X`, `PANELS_Y`)

**Problem**: Spor scroll
- Pozovite `matrix.loop()` u glavnoj petlji
- Smanjite `setScrollSpeed()` vrijednost

## Licenca

MIT License - pogledajte LICENSE datoteku za detalje.

## Napomene

Ova biblioteka je namijenjena za privatnu upotrebu. Kod je dostupan za učenje i modificiranje prema potrebama.