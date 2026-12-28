ESP32LEDMatrix - Kompletni paket za privatnu upotrebu
========================================================

Ovaj paket sadrži sve potrebne biblioteke za rad s LED matricama.

KAKO KORISTITI U NOVOM PROJEKTU:
-------------------------------

1. KOPIRAJ SVE: 
   Kopiraj cijeli "ESP32LEDMatrix_Package" direktorij u "lib/" folder 
   tvog novog PlatformIO projekta

   Struktura će biti:
   tvoj_projekt/
   └── lib/
       └── ESP32LEDMatrix_Package/
           ├── ESP32LEDMatrix/
           ├── MatrixMapping/
           ├── ScrollingText/
           ├── StaticText/
           ├── SimpleFont5x7/
           ├── TextBitmap/
           └── TextDisplayMode/

2. PLATFORMIO.INI:
   Dodaj samo:
   lib_deps = 
       adafruit/Adafruit NeoPixel@^1.15.1

3. U MAIN.CPP:
   // OBAVEZNO definiraj PRIJE include!
   #define PANEL_WIDTH 16
   #define PANEL_HEIGHT 16  
   #define PANELS_X 4
   #define PANELS_Y 1
   #define FLIP_Y 1

   #include "ESP32LEDMatrix.h"

   ESP32LEDMatrix matrix(21, 1024);

   void setup() {
       matrix.begin();
       matrix.showText("Hello!", false, 255, 0, 0);
   }

   void loop() {
       matrix.loop();
   }

GLAVNE FUNKCIJE:
--------------
- showText(tekst, scroll, r, g, b) - prikaz teksta
- showTimer(millis, r, g, b) - prikaz timer-a  
- setBrightness(0-255) - svjetlina
- setScrollSpeed(ms) - brzina scrolla
- setBlink(true/false, ms) - blinkanje
- clear() - obriši matricu

Pogledaj examples/ za više primjera korištenja.