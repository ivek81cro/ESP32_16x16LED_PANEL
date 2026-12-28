/**
 * @file BasicUsage.ino
 * @brief Osnovni primjer korištenja ESP32LEDMatrix biblioteke
 * 
 * Ovaj primjer pokazuje kako:
 * - Inicijalizirati matricu
 * - Prikazati statični tekst
 * - Prikazati scroll tekst
 * - Koristiti timer funkcionalnost
 */

// Konfiguracija matrice - OBAVEZNO definiraj prije #include!
#define PANEL_WIDTH 16      // Širina jednog panela u pikselima
#define PANEL_HEIGHT 16     // Visina jednog panela u pikselima
#define PANELS_X 4          // Broj panela horizontalno 
#define PANELS_Y 1          // Broj panela vertikalno
#define FLIP_Y 1            // Invertiraj Y os (1 = da, 0 = ne)

#include "ESP32LEDMatrix.h"

// Pin konfiguracija
#define LED_PIN 21
#define LED_BRIGHTNESS 50

// Izračunaj ukupan broj piksela
#define NUM_PIXELS (PANEL_WIDTH * PANEL_HEIGHT * PANELS_X * PANELS_Y)

// Kreiraj matricu
ESP32LEDMatrix matrix(LED_PIN, NUM_PIXELS, NEO_GRB + NEO_KHZ800, LED_BRIGHTNESS);

void setup() {
    Serial.begin(115200);
    Serial.println("ESP32LEDMatrix - Basic Usage Example");
    
    // Inicijaliziraj matricu
    matrix.begin();
    
    // Demo sekvenca
    demoSequence();
}

void loop() {
    // Prikaz timer-a
    matrix.showTimer(millis(), 0, 255, 0);  // Zeleni timer
    matrix.loop();  // VAŽNO: pozivaj u svakoj iteraciji za animacije
}

void demoSequence() {
    Serial.println("Demo: Static text");
    
    // 1. Statični tekst - crveni
    matrix.showText("HELLO", false, 255, 0, 0);
    delay(2000);
    
    // 2. Statični tekst s blinkanjem - plavi
    Serial.println("Demo: Blinking text");
    matrix.showText("BLINK", false, 0, 0, 255);
    matrix.setBlink(true, 500);  // Blinkaj svakih 500ms
    delay(3000);
    matrix.setBlink(false);  // Ugasi blinkanje
    
    // 3. Scroll tekst - zeleni
    Serial.println("Demo: Scrolling text");
    matrix.showText("This is scrolling text example!", true, 0, 255, 0);
    delay(8000);  // Pusti da se scroll završi
    
    // 4. Promjena brzine scrolla - žuti
    Serial.println("Demo: Slow scroll");
    matrix.setScrollSpeed(200);  // Sporiji scroll
    matrix.showText("SLOW SCROLL", true, 255, 255, 0);
    delay(5000);
    
    // 5. Brzi scroll - magenta
    Serial.println("Demo: Fast scroll");
    matrix.setScrollSpeed(50);   // Brži scroll
    matrix.showText("FAST!", true, 255, 0, 255);
    delay(3000);
    
    // 6. Promjena svjetline
    Serial.println("Demo: Brightness change");
    matrix.setBrightness(255);   // Maksimalna svjetlina
    matrix.showText("BRIGHT", false, 255, 255, 255);
    delay(1500);
    
    matrix.setBrightness(30);    // Tiha svjetlina
    matrix.showText("DIM", false, 255, 255, 255);
    delay(1500);
    
    matrix.setBrightness(LED_BRIGHTNESS);  // Vrati originalnu
    
    // 7. Različite boje
    Serial.println("Demo: Colors");
    const char* colors[] = {"RED", "GREEN", "BLUE", "WHITE"};
    uint8_t colorValues[][3] = {
        {255, 0, 0},    // Crvena
        {0, 255, 0},    // Zelena  
        {0, 0, 255},    // Plava
        {255, 255, 255} // Bijela
    };
    
    for (int i = 0; i < 4; i++) {
        matrix.showText(colors[i], false, 
                       colorValues[i][0], 
                       colorValues[i][1], 
                       colorValues[i][2]);
        delay(1000);
    }
    
    Serial.println("Demo finished. Starting timer...");
    matrix.clear();
    delay(500);
}