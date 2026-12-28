/**
 * @file standalone_example.ino  
 * @brief Primjer korištenja standalone ESP32LEDMatrix biblioteke
 * 
 * Ova verzija ne ovisi o drugim bibliotekama!
 */

// OBAVEZNO definiraj konfiguraciju matrice PRIJE include!
#define PANEL_WIDTH 16
#define PANEL_HEIGHT 16
#define PANELS_X 4
#define PANELS_Y 1
#define FLIP_Y 1

#include "ESP32LEDMatrix_Standalone.h"

#define LED_PIN 21
#define NUM_PIXELS (PANEL_WIDTH * PANEL_HEIGHT * PANELS_X * PANELS_Y)

ESP32LEDMatrix matrix(LED_PIN, NUM_PIXELS);

void setup() {
    Serial.begin(115200);
    Serial.println("ESP32LEDMatrix Standalone - Test");
    
    matrix.begin();
    matrix.setBrightness(100);
    
    // Test statični tekst
    matrix.showText("HELLO", false, 255, 0, 0);
    delay(2000);
    
    // Test scroll
    matrix.showText("STANDALONE VERSION!", true, 0, 255, 0);
    delay(5000);
    
    Serial.println("Starting timer...");
}

void loop() {
    // Prikaz timer-a
    matrix.showTimer(millis(), 0, 255, 0);
    matrix.loop(); // VAŽNO za animacije
}