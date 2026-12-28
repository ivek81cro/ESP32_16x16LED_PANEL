/**
 * @file AdvancedTimer.ino
 * @brief Napredniji primjer s timer funkcionalnostima i prekidačima
 * 
 * Pokazuje:
 * - Različite načine prikaza vremena
 * - Button kontrolu za promjenu režima
 * - Countdown timer
 * - Stopwatch funkcionalnost
 */

// Konfiguracija matrice
#define PANEL_WIDTH 16
#define PANEL_HEIGHT 16
#define PANELS_X 4
#define PANELS_Y 1
#define FLIP_Y 1

#include "ESP32LEDMatrix.h"

#define LED_PIN 21
#define BUTTON_PIN 0  // Boot button na ESP32
#define NUM_PIXELS (PANEL_WIDTH * PANEL_HEIGHT * PANELS_X * PANELS_Y)

ESP32LEDMatrix matrix(LED_PIN, NUM_PIXELS);

// Timer stanja
enum TimerMode {
    RUNNING_TIME,   // Pokazuje koliko dugo radi
    STOPWATCH,      // Štoperica
    COUNTDOWN       // Odbrojavanje
};

TimerMode currentMode = RUNNING_TIME;
unsigned long lastButtonPress = 0;
unsigned long stopwatchStart = 0;
unsigned long countdownStart = 0;
const unsigned long countdownDuration = 60000; // 60 sekundi
bool stopwatchRunning = false;
bool countdownRunning = false;

void setup() {
    Serial.begin(115200);
    Serial.println("ESP32LEDMatrix - Advanced Timer Example");
    
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    
    matrix.begin();
    matrix.setBrightness(100);
    
    // Pokaži početni način rada
    showModeMessage();
}

void loop() {
    handleButton();
    
    switch (currentMode) {
        case RUNNING_TIME:
            showRunningTime();
            break;
            
        case STOPWATCH:
            showStopwatch();
            break;
            
        case COUNTDOWN:
            showCountdown();
            break;
    }
    
    matrix.loop();
    delay(10);
}

void handleButton() {
    if (digitalRead(BUTTON_PIN) == LOW) {
        if (millis() - lastButtonPress > 300) { // Debounce
            lastButtonPress = millis();
            
            if (currentMode == STOPWATCH) {
                // Toggle stopwatch
                if (stopwatchRunning) {
                    stopwatchRunning = false;
                    Serial.println("Stopwatch paused");
                } else {
                    stopwatchStart = millis();
                    stopwatchRunning = true;
                    Serial.println("Stopwatch started");
                }
            } else if (currentMode == COUNTDOWN) {
                // Toggle countdown
                if (countdownRunning) {
                    countdownRunning = false;
                    Serial.println("Countdown paused");
                } else {
                    countdownStart = millis();
                    countdownRunning = true;
                    Serial.println("Countdown started");
                }
            } else {
                // Promijeni način rada
                switchMode();
            }
        }
    }
}

void switchMode() {
    currentMode = (TimerMode)((currentMode + 1) % 3);
    
    // Reset timer states
    stopwatchRunning = false;
    countdownRunning = false;
    
    showModeMessage();
    delay(1500);
}

void showModeMessage() {
    String modeText;
    uint8_t r = 255, g = 255, b = 255;
    
    switch (currentMode) {
        case RUNNING_TIME:
            modeText = "UPTIME";
            r = 0; g = 255; b = 0; // Zeleno
            break;
        case STOPWATCH:
            modeText = "STOPWATCH";
            r = 0; g = 0; b = 255; // Plavo
            break;
        case COUNTDOWN:
            modeText = "COUNTDOWN";
            r = 255; g = 0; b = 0; // Crveno
            break;
    }
    
    matrix.showText(modeText, true, r, g, b);
    Serial.println("Mode: " + modeText);
}

void showRunningTime() {
    // Pokazuje koliko dugo sistem radi
    matrix.showTimer(millis(), 0, 255, 0); // Zeleno
}

void showStopwatch() {
    if (stopwatchRunning) {
        unsigned long elapsed = millis() - stopwatchStart;
        matrix.showTimer(elapsed, 0, 0, 255); // Plavo kada radi
    } else {
        // Blinkaj kad je pauziran
        static unsigned long lastBlink = 0;
        static bool blinkState = false;
        
        if (millis() - lastBlink > 500) {
            lastBlink = millis();
            blinkState = !blinkState;
            
            if (blinkState) {
                unsigned long elapsed = millis() - stopwatchStart;
                matrix.showTimer(elapsed, 100, 100, 255); // Tamno plavo
            } else {
                matrix.clear();
            }
        }
    }
}

void showCountdown() {
    if (countdownRunning) {
        unsigned long elapsed = millis() - countdownStart;
        
        if (elapsed < countdownDuration) {
            unsigned long remaining = countdownDuration - elapsed;
            
            // Promijeni boju kako se približava kraju
            uint8_t r, g, b;
            if (remaining > 30000) {
                r = 0; g = 255; b = 0;    // Zeleno (>30s)
            } else if (remaining > 10000) {
                r = 255; g = 255; b = 0;  // Žuto (10-30s)
            } else {
                r = 255; g = 0; b = 0;    // Crveno (<10s)
            }
            
            matrix.showTimer(remaining, r, g, b);
            
        } else {
            // Završen countdown - blink crveno
            countdownRunning = false;
            flashCountdownEnd();
        }
    } else {
        // Prikaz početnog vremena
        matrix.showTimer(countdownDuration, 255, 100, 100);
    }
}

void flashCountdownEnd() {
    // Brza animacija kad countdown završi
    for (int i = 0; i < 6; i++) {
        matrix.showText("00:00:000", false, 255, 0, 0);
        delay(200);
        matrix.clear();
        delay(200);
    }
    
    matrix.showText("DONE!", true, 255, 0, 0);
    delay(2000);
}