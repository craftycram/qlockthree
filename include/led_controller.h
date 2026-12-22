#ifndef LED_CONTROLLER_H
#define LED_CONTROLLER_H

#include <FastLED.h>
#include <Preferences.h>
#include "config.h"
#include "led_mapping_manager.h"
#include "birthday_manager.h"
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>

// qlockthree LED patterns and animations
enum class LEDPattern {
    OFF,
    SOLID_COLOR,
    RAINBOW,
    BREATHING,
    CLOCK_DISPLAY,
    SETUP_MODE,
    UPDATE_MODE,
    STARTUP_ANIMATION
};

// All public methods lock the LED data themselves: the animation task and the main
// loop both draw, and on dual-core chips (ESP32, ESP32-S3) they can run in parallel.
class LEDController {
public:
    LEDController();
    void begin(int brightness = 128); // LED pin: board profile, LED count: selected mapping
    void update();
    
    // Pattern control
    void setPattern(LEDPattern pattern);
    void setSolidColor(CRGB color);
    void setBrightness(uint8_t brightness);
    void setSpeed(uint8_t speed);
    
    // qlockthree specific functions
    void showTime(int hours, int minutes);
    void showTime(int hours, int minutes, int weekday);
    void showBirthdayOnly();
    void showBirthdayOverlay(int hours, int minutes, int weekday);
    bool shouldShowBirthdayInAlternateMode();  // Returns true when birthday should show in alternate mode
    void showSetupMode();
    void showUpdateMode();
    void showWiFiConnecting();
    void showError();
    void showStartupAnimation();
    
    // Status LED functions
    void setWiFiStatusLED(uint8_t state); // 0=off, 1=connecting, 2=AP mode
    void setTimeOTAStatusLED(uint8_t state); // 0=off, 1=OTA update, 2=OTA success, 3=OTA error, 4=NTP sync
    void setUpdateStatusLED(uint8_t state); // 0=off, 1=checking, 2=downloading, 3=update success, 4=update error
    void setCloudStatusLED(uint8_t state); // 0=off, 1=pairing (purple), 2=connecting (white), 3=success, 4=error
    void updateStatusLEDs();
    void setStatusLEDsEnabled(bool enabled); // Enable/disable status LED system
    
    // Mapping management
    void setMapping(MappingType type);
    void setCustomMapping(const char* mappingId);
    LEDMappingManager* getMappingManager() { return &mappingManager; }

    // Birthday manager
    void setBirthdayManager(BirthdayManager* manager) { birthdayManager = manager; }
    
    // Utility functions
    void clear();
    void fill(CRGB color);
    void setPixel(int index, CRGB color);
    CRGB getPixel(int index);
    void show();
    
    // Configuration management
    void saveSettings();
    void setNumLeds(int count);
    
    // Status getters
    LEDPattern getCurrentPattern() const { return currentPattern; }
    uint8_t getBrightness() const { return brightness; }
    uint8_t getSpeed() const { return speed; }
    int getNumLeds() const { return numLeds; }
    int getDataPin() const { return LED_DATA_PIN; }
    CRGB getSolidColor() const { return solidColor; }

private:
    Preferences preferences;
    LEDMappingManager mappingManager;
    BirthdayManager* birthdayManager;
    CLEDController* strip; // FastLED's output for the LED strip
    CRGB* leds;
    bool* ledStates; // State array for mapping calculations
    int numLeds;
    uint8_t brightness;
    uint8_t speed;
    LEDPattern currentPattern;
    CRGB solidColor;
    
    // Animation state
    unsigned long lastUpdate;
    uint8_t animationStep;
    uint16_t hue;
    
    // Startup animation state
    unsigned long startupAnimationStart;
    uint16_t startupAnimationStep;
    bool startupAnimationComplete;
    
    // Status LED state
    uint8_t wifiStatusState;
    uint8_t timeOTAStatusState;
    uint8_t updateStatusState;
    uint8_t cloudStatusState;
    unsigned long statusLEDUpdate;
    uint8_t statusLEDStep;
    bool statusLEDsEnabled;

    // Birthday alternate mode state
    unsigned long birthdayAlternateTimer;
    bool showBirthdayNow;
    
    // FreeRTOS task management
    TaskHandle_t ledTaskHandle;
    SemaphoreHandle_t ledMutex; // Recursive: locked methods may call each other
    bool taskRunning;
    
    // Static task function
    static void ledTaskFunction(void* parameter);
    void ledTaskLoop();
    
    // Pattern implementations
    void updateRainbow();
    void updateBreathing();
    void updateSetupMode();
    void updateUpdateMode();
    void updateStartupAnimation();
    
};

#endif // LED_CONTROLLER_H
