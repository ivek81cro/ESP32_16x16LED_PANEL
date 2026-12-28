/**
 * @file ESP32LEDMatrix_Standalone.cpp
 * @brief Implementacija standalone ESP32LEDMatrix
 */

#include "ESP32LEDMatrix_Standalone.h"

// 5x7 font data (pojednostavljeno)
const uint8_t FONT_5X7[96][5] PROGMEM = {
    {0x00, 0x00, 0x00, 0x00, 0x00}, // (space)
    {0x00, 0x00, 0x5F, 0x00, 0x00}, // !
    {0x00, 0x07, 0x00, 0x07, 0x00}, // "
    {0x14, 0x7F, 0x14, 0x7F, 0x14}, // #
    {0x24, 0x2A, 0x7F, 0x2A, 0x12}, // $
    {0x23, 0x13, 0x08, 0x64, 0x62}, // %
    {0x36, 0x49, 0x55, 0x22, 0x50}, // &
    {0x00, 0x05, 0x03, 0x00, 0x00}, // '
    {0x00, 0x1C, 0x22, 0x41, 0x00}, // (
    {0x00, 0x41, 0x22, 0x1C, 0x00}, // )
    {0x08, 0x2A, 0x1C, 0x2A, 0x08}, // *
    {0x08, 0x08, 0x3E, 0x08, 0x08}, // +
    {0x00, 0x50, 0x30, 0x00, 0x00}, // ,
    {0x08, 0x08, 0x08, 0x08, 0x08}, // -
    {0x00, 0x60, 0x60, 0x00, 0x00}, // .
    {0x20, 0x10, 0x08, 0x04, 0x02}, // /
    {0x3E, 0x51, 0x49, 0x45, 0x3E}, // 0
    {0x00, 0x42, 0x7F, 0x40, 0x00}, // 1
    {0x42, 0x61, 0x51, 0x49, 0x46}, // 2
    {0x21, 0x41, 0x45, 0x4B, 0x31}, // 3
    {0x18, 0x14, 0x12, 0x7F, 0x10}, // 4
    {0x27, 0x45, 0x45, 0x45, 0x39}, // 5
    {0x3C, 0x4A, 0x49, 0x49, 0x30}, // 6
    {0x01, 0x71, 0x09, 0x05, 0x03}, // 7
    {0x36, 0x49, 0x49, 0x49, 0x36}, // 8
    {0x06, 0x49, 0x49, 0x29, 0x1E}, // 9
    {0x00, 0x36, 0x36, 0x00, 0x00}, // :
    {0x00, 0x56, 0x36, 0x00, 0x00}, // ;
    {0x00, 0x08, 0x14, 0x22, 0x41}, // <
    {0x14, 0x14, 0x14, 0x14, 0x14}, // =
    {0x41, 0x22, 0x14, 0x08, 0x00}, // >
    {0x02, 0x01, 0x51, 0x09, 0x06}, // ?
    {0x32, 0x49, 0x79, 0x41, 0x3E}, // @
    {0x7E, 0x11, 0x11, 0x11, 0x7E}, // A
    {0x7F, 0x49, 0x49, 0x49, 0x36}, // B
    {0x3E, 0x41, 0x41, 0x41, 0x22}, // C
    {0x7F, 0x41, 0x41, 0x22, 0x1C}, // D
    {0x7F, 0x49, 0x49, 0x49, 0x41}, // E
    {0x7F, 0x09, 0x09, 0x01, 0x01}, // F
    {0x3E, 0x41, 0x41, 0x51, 0x32}, // G
    {0x7F, 0x08, 0x08, 0x08, 0x7F}, // H
    {0x00, 0x41, 0x7F, 0x41, 0x00}, // I
    {0x20, 0x40, 0x41, 0x3F, 0x01}, // J
    {0x7F, 0x08, 0x14, 0x22, 0x41}, // K
    {0x7F, 0x40, 0x40, 0x40, 0x40}, // L
    {0x7F, 0x02, 0x04, 0x02, 0x7F}, // M
    {0x7F, 0x04, 0x08, 0x10, 0x7F}, // N
    {0x3E, 0x41, 0x41, 0x41, 0x3E}, // O
    {0x7F, 0x09, 0x09, 0x09, 0x06}, // P
    {0x3E, 0x41, 0x51, 0x21, 0x5E}, // Q
    {0x7F, 0x09, 0x19, 0x29, 0x46}, // R
    {0x46, 0x49, 0x49, 0x49, 0x31}, // S
    {0x01, 0x01, 0x7F, 0x01, 0x01}, // T
    {0x3F, 0x40, 0x40, 0x40, 0x3F}, // U
    {0x1F, 0x20, 0x40, 0x20, 0x1F}, // V
    {0x7F, 0x20, 0x18, 0x20, 0x7F}, // W
    {0x63, 0x14, 0x08, 0x14, 0x63}, // X
    {0x03, 0x04, 0x78, 0x04, 0x03}, // Y
    {0x61, 0x51, 0x49, 0x45, 0x43}, // Z
};

ESP32LEDMatrix::ESP32LEDMatrix(uint8_t pin, uint16_t numPixels, 
                               neoPixelType pixelType, uint8_t brightness)
    : strip(numPixels, pin, pixelType) {
    strip.setBrightness(brightness);
}

void ESP32LEDMatrix::begin() {
    strip.begin();
    strip.clear();
    strip.show();
}

uint16_t ESP32LEDMatrix::displayToIndex(uint8_t x, uint8_t y) {
    if (x >= MATRIX_WIDTH || y >= MATRIX_HEIGHT) return 0;
    
    if (FLIP_Y) {
        y = MATRIX_HEIGHT - 1 - y;
    }
    
    uint8_t panelX = x / PANEL_WIDTH;
    uint8_t panelY = y / PANEL_HEIGHT;
    uint8_t localX = x % PANEL_WIDTH;
    uint8_t localY = y % PANEL_HEIGHT;
    
    uint16_t panelIndex = panelY * PANELS_X + panelX;
    uint16_t baseIndex = panelIndex * PANEL_WIDTH * PANEL_HEIGHT;
    
    uint16_t localIndex;
    if (localY % 2 == 0) {
        localIndex = localY * PANEL_WIDTH + localX;
    } else {
        localIndex = localY * PANEL_WIDTH + (PANEL_WIDTH - 1 - localX);
    }
    
    return baseIndex + localIndex;
}

uint8_t ESP32LEDMatrix::getFontData(char c, uint8_t row) {
    if (c < 32 || c > 126) return 0;
    return pgm_read_byte(&FONT_5X7[c - 32][row]);
}

void ESP32LEDMatrix::drawChar(char c, int16_t x, int16_t y, uint32_t color, uint8_t fontScale) {
    for (uint8_t col = 0; col < 5; col++) {
        uint8_t fontCol = getFontData(c, col);
        for (uint8_t row = 0; row < 7; row++) {
            if (fontCol & (1 << row)) {
                for (uint8_t sx = 0; sx < fontScale; sx++) {
                    for (uint8_t sy = 0; sy < fontScale; sy++) {
                        int16_t px = x + col * fontScale + sx;
                        int16_t py = y + row * fontScale + sy;
                        if (px >= 0 && px < MATRIX_WIDTH && py >= 0 && py < MATRIX_HEIGHT) {
                            strip.setPixelColor(displayToIndex(px, py), color);
                        }
                    }
                }
            }
        }
    }
}

void ESP32LEDMatrix::drawText(const String& text, int16_t x, int16_t y, uint32_t color, uint8_t fontScale) {
    int16_t cursorX = x;
    for (size_t i = 0; i < text.length(); i++) {
        drawChar(text[i], cursorX, y, color, fontScale);
        cursorX += 6 * fontScale; // 5 + 1 space
    }
}

void ESP32LEDMatrix::showText(const String& text, bool scroll, uint8_t r, uint8_t g, uint8_t b, uint8_t fontScale) {
    uint32_t color = strip.Color(r, g, b);
    
    if (scroll) {
        isScrolling = true;
        isStaticMode = false;
        scrollText = text;
        scrollColor = color;
        scrollFontScale = fontScale;
        scrollX = MATRIX_WIDTH;
    } else {
        isScrolling = false;
        isStaticMode = true;
        staticText = text;
        staticColor = color;
        staticFontScale = fontScale;
        
        strip.clear();
        drawText(text, 1, 0, color, fontScale);
        strip.show();
    }
}

void ESP32LEDMatrix::showTimer(unsigned long milliseconds, uint8_t r, uint8_t g, uint8_t b) {
    unsigned long ms = milliseconds % 1000;
    unsigned long totalSec = milliseconds / 1000;
    unsigned long min = totalSec / 60;
    unsigned long sec = totalSec % 60;
    
    char timeStr[16];
    snprintf(timeStr, sizeof(timeStr), "%02lu:%02lu:%03lu", min, sec, ms);
    
    if (strcmp(timeStr, lastTimeStr) != 0) {
        showText(String(timeStr), false, r, g, b, 1);
        strncpy(lastTimeStr, timeStr, sizeof(lastTimeStr));
    }
}

void ESP32LEDMatrix::setScrollSpeed(uint16_t delayMs) {
    scrollDelay = delayMs;
}

void ESP32LEDMatrix::setBlink(bool enable, uint16_t intervalMs) {
    blinkEnabled = enable;
    blinkInterval = intervalMs;
    blinkState = true;
}

void ESP32LEDMatrix::setBrightness(uint8_t brightness) {
    strip.setBrightness(brightness);
}

void ESP32LEDMatrix::clear() {
    strip.clear();
    strip.show();
}

void ESP32LEDMatrix::loop() {
    unsigned long now = millis();
    
    if (isScrolling) {
        if (now - lastScrollUpdate >= scrollDelay) {
            lastScrollUpdate = now;
            
            strip.clear();
            drawText(scrollText, scrollX, 0, scrollColor, scrollFontScale);
            strip.show();
            
            scrollX--;
            int16_t textWidth = scrollText.length() * 6 * scrollFontScale;
            if (scrollX < -textWidth) {
                scrollX = MATRIX_WIDTH;
            }
        }
    } else if (isStaticMode && blinkEnabled) {
        if (now - lastBlinkTime >= blinkInterval) {
            lastBlinkTime = now;
            blinkState = !blinkState;
            
            if (blinkState) {
                strip.clear();
                drawText(staticText, 1, 0, staticColor, staticFontScale);
                strip.show();
            } else {
                strip.clear();
                strip.show();
            }
        }
    }
}