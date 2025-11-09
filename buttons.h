#ifndef BUTTONS
#define BUTTONS

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>


// Button pins
#define BUTTON_RELOAD_PIN 9
#define BUTTON_MOVE_PIN 16
#define BUTTON_BREAK_PIN 14
#define BUTTON_PLACE_PIN 15

#define DEBOUNCE_DELAY 100             // ms between accepted button events
#define PUSH_HOLD_DELAY 1000           // ms to hold button before repeating actions
#define PUSH_HOLD_REPEAT 50            // ms between repeated actions when holding button

// Button class for debouncing and push-hold
class Button {
public:
  int PIN;
  unsigned long last_change;
  int state;
  unsigned long last_trigger;

  Button(int pin) {
    this->PIN = pin;
    this->last_change = 0;
    this->state = 0;
    this->last_trigger = 0;
  }

  boolean shouldTrigger(){
    int newState = digitalRead((PIN));
    boolean will_trigger = false;
    int change_diff = millis() - last_change;
    int trigger_diff = millis() - last_trigger;
    if(state == HIGH && newState == LOW && trigger_diff > DEBOUNCE_DELAY){
      will_trigger = true;
    }else if(newState == LOW && state == LOW && change_diff > PUSH_HOLD_DELAY && trigger_diff > PUSH_HOLD_REPEAT){
      will_trigger = true;
    }

    if(newState != state){
      last_change = millis();
      state = newState;
    }
    if(will_trigger){
      last_trigger = millis();
    }
    return will_trigger;
  }
};


Button reload_button(BUTTON_RELOAD_PIN);
Button place_button(BUTTON_PLACE_PIN);
Button move_button(BUTTON_MOVE_PIN);
Button break_button(BUTTON_BREAK_PIN);

void ButtonsSetup() {
  Wire.begin();

  Serial.begin(115200); // set communication speed for the serial monitor
  //while (!Serial) delay(10);  // wait for serial port to open!

  Serial.println(F("Booting"));

  pinMode(BUTTON_RELOAD_PIN, INPUT_PULLUP);
  pinMode(BUTTON_PLACE_PIN, INPUT_PULLUP);
  pinMode(BUTTON_MOVE_PIN, INPUT_PULLUP);
  pinMode(BUTTON_BREAK_PIN, INPUT_PULLUP);
}





#endif