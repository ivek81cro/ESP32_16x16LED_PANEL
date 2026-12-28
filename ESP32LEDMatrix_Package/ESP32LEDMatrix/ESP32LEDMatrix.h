/**
 * @file ESP32LEDMatrix.h
 * @brief Glavna biblioteka za upravljanje LED matričnim displejima s ESP32
 * 
 * Ova biblioteka pruža kompletno rješenje za:
 * - Prikaz statičnog i scroll teksta
 * - Mapiranje matrica s više panela (serpentin layout)
 * - Jednostavan font sustav
 * - Blinkanje i animacije
 * 
 * Korištenje:
 * @code
 * #include "ESP32LEDMatrix.h"
 * 
 * ESP32LEDMatrix matrix(LED_PIN, NUM_PIXELS);
 * matrix.begin();
 * matrix.showText("Hello World", true); // scroll tekst
 * matrix.showText("12:34", false); // statični tekst
 * @endcode
 * 
 * @author ESP32LEDMatrix Library
 * @version 1.0.0
 */

#pragma once

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

// Uključi sve potrebne komponente
#include "MatrixMapping.h"
#include "ScrollingText.h" 
#include "StaticText.h"
#include "TextDisplayMode.h"
#include "ScrollingTextDisplay.h"
#include "StaticTextDisplay.h"
#include "SimpleFont5x7.h"

/**
 * @brief Glavna klasa za upravljanje LED matricom
 */
class ESP32LEDMatrix {
public:
    /**
     * @brief Konstruktor
     * @param pin GPIO pin za LED traku
     * @param numPixels Ukupan broj piksela
     * @param pixelType Tip piksela (NEO_GRB + NEO_KHZ800 default)
     * @param brightness Početna svjetlina (0-255)
     */
    ESP32LEDMatrix(uint8_t pin, uint16_t numPixels, 
                   neoPixelType pixelType = NEO_GRB + NEO_KHZ800, 
                   uint8_t brightness = 50);
    
    /**
     * @brief Inicijalizacija matrice
     */
    void begin();
    
    /**
     * @brief Prikaz teksta na matrici
     * @param text Tekst za prikaz
     * @param scroll True za scroll, false za statični prikaz
     * @param r Crvena komponenta (0-255)
     * @param g Zelena komponenta (0-255) 
     * @param b Plava komponenta (0-255)
     * @param fontScale Skala fonta (1-4)
     */
    void showText(const String& text, bool scroll = false, 
                  uint8_t r = 255, uint8_t g = 255, uint8_t b = 255, 
                  uint8_t fontScale = 1);
    
    /**
     * @brief Postavka boje teksta
     * @param r Crvena (0-255)
     * @param g Zelena (0-255)
     * @param b Plava (0-255)
     */
    void setTextColor(uint8_t r, uint8_t g, uint8_t b);
    
    /**
     * @brief Postavka brzine scrollanja
     * @param delayMs Pauza između koraka u ms
     */
    void setScrollSpeed(uint16_t delayMs);
    
    /**
     * @brief Omogućavanje/onemogućavanje blinkanja
     * @param enable True za omogućavanje
     * @param intervalMs Interval blinkanja u ms
     */
    void setBlink(bool enable, uint16_t intervalMs = 500);
    
    /**
     * @brief Postavka svjetline
     * @param brightness Svjetlina (0-255)
     */
    void setBrightness(uint8_t brightness);
    
    /**
     * @brief Čišćenje matrice
     */
    void clear();
    
    /**
     * @brief Update animacija - pozivaj u loop()
     */
    void loop();
    
    /**
     * @brief Pristup osnovnoj NeoPixel instanci
     * @return Reference na Adafruit_NeoPixel objekt
     */
    Adafruit_NeoPixel& getStrip() { return strip; }
    
    /**
     * @brief Prikaz vremena u formatu mm:ss:ms
     * @param milliseconds Vrijeme u ms
     * @param r Crvena komponenta
     * @param g Zelena komponenta  
     * @param b Plava komponenta
     */
    void showTimer(unsigned long milliseconds, uint8_t r = 0, uint8_t g = 255, uint8_t b = 0);
    
    /**
     * @brief Provjera je li scroll aktivan
     */
    bool isScrolling() const;

private:
    Adafruit_NeoPixel strip;
    ScrollingText* scroller;
    StaticText* staticText;
    StaticTextDisplay* staticDisplay;
    ScrollingTextDisplay* scrollDisplay;
    TextDisplayMode* textDisplay;
    
    uint8_t currentR = 255, currentG = 255, currentB = 255;
    uint8_t currentFontScale = 1;
    char lastTimeStr[16] = "";
};