ESP32LEDMatrix_Standalone - Jednostavna za kopiranje
======================================================

Ova verzija sadrži sve u 2 datoteke i ne ovisi o drugim bibliotekama!

KAKO KORISTITI:
--------------

1. KOPIRAJ SAMO 3 DATOTEKE:
   - ESP32LEDMatrix_Standalone.h
   - ESP32LEDMatrix_Standalone.cpp  
   - example.ino (opcionalno)

2. STAVI U lib/ DIREKTORIJ tvog projekta:
   tvoj_projekt/
   └── lib/
       └── ESP32LEDMatrix_Standalone/
           ├── ESP32LEDMatrix_Standalone.h
           ├── ESP32LEDMatrix_Standalone.cpp
           └── example.ino

3. PLATFORMIO.INI:
   lib_deps = 
       adafruit/Adafruit NeoPixel@^1.15.1

4. U MAIN.CPP:
   #define PANEL_WIDTH 16
   #define PANEL_HEIGHT 16  
   #define PANELS_X 4
   #define PANELS_Y 1
   #define FLIP_Y 1

   #include "ESP32LEDMatrix_Standalone.h"

   ESP32LEDMatrix matrix(21, 1024);

   void setup() {
       matrix.begin();
       matrix.showText("Hello!", false, 255, 0, 0);
   }

   void loop() {
       matrix.loop();
   }

PREDNOSTI:
---------
- Samo 3 datoteke za kopiranje
- Nema ovisnosti o drugim bibliotekama
- Jednostavno za korištenje
- Sadrži sve osnovne funkcije

FUNKCIJE:
--------
- showText() - prikaz teksta  
- showTimer() - timer prikaz
- setScrollSpeed() - brzina scrolla
- setBlink() - blinkanje
- setBrightness() - svjetlina