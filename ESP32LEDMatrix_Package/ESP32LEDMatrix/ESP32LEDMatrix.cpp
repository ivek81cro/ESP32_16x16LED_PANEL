/**
 * @file ESP32LEDMatrix.cpp
 * @brief Implementacija glavne ESP32LEDMatrix klase
 */

#include "ESP32LEDMatrix.h"
#include <stdio.h>

ESP32LEDMatrix::ESP32LEDMatrix(uint8_t pin, uint16_t numPixels, 
                               neoPixelType pixelType, uint8_t brightness)
    : strip(numPixels, pin, pixelType) {
    
    // Kreiraj instance komponenti
    scroller = new ScrollingText(strip);
    staticText = new StaticText(strip);
    staticDisplay = new StaticTextDisplay(*staticText);
    scrollDisplay = new ScrollingTextDisplay(*scroller);
    textDisplay = new TextDisplayMode(*staticDisplay, *scrollDisplay);
    
    strip.setBrightness(brightness);
}

void ESP32LEDMatrix::begin() {
    strip.begin();
    strip.clear();
    strip.show();
}

void ESP32LEDMatrix::showText(const String& text, bool scroll, 
                              uint8_t r, uint8_t g, uint8_t b, 
                              uint8_t fontScale) {
    currentR = r;
    currentG = g;
    currentB = b;
    currentFontScale = fontScale;
    
    textDisplay->showText(text, scroll, r, g, b, fontScale);
}

void ESP32LEDMatrix::setTextColor(uint8_t r, uint8_t g, uint8_t b) {
    currentR = r;
    currentG = g;
    currentB = b;
}

void ESP32LEDMatrix::setScrollSpeed(uint16_t delayMs) {
    if (scroller) {
        scroller->setSpeed(delayMs);
    }
}

void ESP32LEDMatrix::setBlink(bool enable, uint16_t intervalMs) {
    if (staticDisplay) {
        staticDisplay->setBlink(enable, intervalMs);
    }
}

void ESP32LEDMatrix::setBrightness(uint8_t brightness) {
    strip.setBrightness(brightness);
}

void ESP32LEDMatrix::clear() {
    strip.clear();
    strip.show();
}

void ESP32LEDMatrix::loop() {
    if (textDisplay) {
        textDisplay->loop();
    }
}

void ESP32LEDMatrix::showTimer(unsigned long milliseconds, uint8_t r, uint8_t g, uint8_t b) {
    unsigned long ms = milliseconds % 1000;
    unsigned long totalSec = milliseconds / 1000;
    unsigned long min = totalSec / 60;
    unsigned long sec = totalSec % 60;
    
    char timeStr[16];
    snprintf(timeStr, sizeof(timeStr), "%02lu:%02lu:%03lu", min, sec, ms);
    
    // Render samo ako se tekst promijenio
    if (strcmp(timeStr, lastTimeStr) != 0) {
        showText(String(timeStr), false, r, g, b, 1);
        strncpy(lastTimeStr, timeStr, sizeof(lastTimeStr));
    }
}

bool ESP32LEDMatrix::isScrolling() const {
    // Povrati true ako je trenutno aktivan scroll display
    return (textDisplay && scroller);
}