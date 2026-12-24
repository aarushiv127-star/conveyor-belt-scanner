#include "SoftwareSerial.h"
#include "DFRobotDFPlayerMini.h"

// Set up software serial for DFPlayer Mini on pins 10 (RX) and 11 (TX)
SoftwareSerial softSerial(10, 11); 
DFRobotDFPlayerMini myDFPlayer;

// Pin Definitions
const int irSensorPin = 8;     // IR Break Beam Sensor input pin
const int resetButtonPin = 12;  // Control button pin

// Variables for counting and button debouncing/timing
int itemCounter = 0;
bool lastSensorState = HIGH;  // Default previous state of sensor to HIGH when beam is unbroken
unsigned long buttonPressStartTime = 0;
bool buttonWasPressed = false;
const unsigned long RESET_HOLD_TIME = 3000; // 3 seconds hold for reset

void setup() {
  // Initialize serial communications
  softSerial.begin(9600);
  Serial.begin(9600);

  // Initialize pins
  pinMode(irSensorPin, INPUT_PULLUP);
  pinMode(resetButtonPin, INPUT_PULLUP);

  Serial.println("Setting up DFPlayer Mini...");
  
  if (!myDFPlayer.begin(softSerial, false)) { 
    Serial.println("Unable to begin: check connection or SD card!");
    while(true); 
  }
  
  Serial.println("Setting DFPlayer Mini volume.");
  myDFPlayer.volume(30); // Set volume level (0 to 30)
}

void loop() {
  // --- Break Beam Detection & Item Count ---
  bool currentSensorState = digitalRead(irSensorPin);
  
  // Detect beam break (assuming LOW when an item passes through)
  if (lastSensorState == HIGH && currentSensorState == LOW) {
    // The maximum number of items allowed to be scanned is 50.
    if (itemCounter < 50) {
      itemCounter++;
      Serial.print("Item scanned. Count: ");
      Serial.println(itemCounter);
      myDFPlayer.play(itemCounter); 
    }
    delay(200); 
  }
  lastSensorState = currentSensorState;

  // ----------- Control Button -----------
  bool currentButtonState = digitalRead(resetButtonPin);

  // Button is pressed (Active LOW)
  if (currentButtonState == LOW) {
    if (!buttonWasPressed) {
      delay(25);
      buttonPressStartTime = millis(); // Start time
      buttonWasPressed = true;
    } else {
      // Check if button has been held down for 3 seconds
      if (millis() - buttonPressStartTime >= RESET_HOLD_TIME) {
        itemCounter = 0;
        Serial.println("Counter reset to 0.");
        myDFPlayer.play(0); 
        
        // Wait until button is released to prevent repeated triggers
        while (digitalRead(resetButtonPin) == LOW) {
          delay(10);
        }
        delay(50);
        buttonWasPressed = false;
      }
    }
  } else {
    buttonWasPressed = false;
  }
}
