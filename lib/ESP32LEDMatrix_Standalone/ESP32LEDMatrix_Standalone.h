/**
 * @file ESP32LEDMatrix_Standalone.h  
 * @brief Standalone verzija ESP32LEDMatrix biblioteke - sve u jednoj datoteci
 * 
 * Ova verzija ne ovisi o drugim bibliotekama iz lib/ foldera.
 * Direktno implementira potrebnu funkcionalnost.
 */

#pragma once

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <vector>

// Matrix konfiguracija - mora se definirati prije include!
#ifndef PANEL_WIDTH
#define PANEL_WIDTH 16
#endif
#ifndef PANEL_HEIGHT
#define PANEL_HEIGHT 16
#endif
#ifndef PANELS_X
#define PANELS_X 4
#endif
#ifndef PANELS_Y
#define PANELS_Y 1
#endif
#ifndef FLIP_Y
#define FLIP_Y 1
#endif

#define MATRIX_WIDTH (PANEL_WIDTH * PANELS_X)
#define MATRIX_HEIGHT (PANEL_HEIGHT * PANELS_Y)

/**
 * @brief Standalone ESP32LEDMatrix klasa
 * Sve funkcionalnosti ugrađene u jednu klasu
 */
class ESP32LEDMatrix {
public:
    /**
     * @brief Konstruktor
     */
    ESP32LEDMatrix(uint8_t pin, uint16_t numPixels, 
                   neoPixelType pixelType = NEO_GRB + NEO_KHZ800, 
                   uint8_t brightness = 50);
    
    void begin();
    void showText(const String& text, bool scroll = false, 
                  uint8_t r = 255, uint8_t g = 255, uint8_t b = 255, 
                  uint8_t fontScale = 1);
    void showTimer(unsigned long milliseconds, uint8_t r = 0, uint8_t g = 255, uint8_t b = 0);
    void setTextColor(uint8_t r, uint8_t g, uint8_t b);
    void setScrollSpeed(uint16_t delayMs);
    void setBlink(bool enable, uint16_t intervalMs = 500);
    void setBrightness(uint8_t brightness);
    void clear();
    void loop();
    
    Adafruit_NeoPixel& getStrip() { return strip; }

private:
    Adafruit_NeoPixel strip;
    
    // Matrix mapping
    uint16_t displayToIndex(uint8_t x, uint8_t y);
    
    // Font data (5x7)
    void drawChar(char c, int16_t x, int16_t y, uint32_t color, uint8_t fontScale);
    void drawText(const String& text, int16_t x, int16_t y, uint32_t color, uint8_t fontScale);
    uint8_t getFontData(char c, uint8_t row);
    
    // Scroll functionality
    String scrollText = "";
    bool isScrolling = false;
    int16_t scrollX = MATRIX_WIDTH;
    unsigned long lastScrollUpdate = 0;
    uint16_t scrollDelay = 50;
    uint32_t scrollColor = 0xFFFFFF;
    uint8_t scrollFontScale = 1;
    
    // Static text functionality  
    String staticText = "";
    bool isStaticMode = false;
    uint32_t staticColor = 0xFFFFFF;
    uint8_t staticFontScale = 1;
    
    // Blink functionality
    bool blinkEnabled = false;
    unsigned long lastBlinkTime = 0;
    uint16_t blinkInterval = 500;
    bool blinkState = true;
    
    // Timer
    char lastTimeStr[16] = "";
};