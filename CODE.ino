#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD Configuration (I2C address 0x27, 16 columns, 2 rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// IR Sensor Pins
const int IR_ENTER = 2;  // D2 - Entry sensor
const int IR_EXIT = 4;   // D4 - Exit sensor

// Variables
int peopleCount = 0;
bool enterSensorTriggered = false;
bool exitSensorTriggered = false;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 500; // 500ms debounce

void setup() {
  // Initialize serial for debugging
  Serial.begin(9600);
  
  // Initialize IR sensors as INPUT
  pinMode(IR_ENTER, INPUT);
  pinMode(IR_EXIT, INPUT);
  
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  
  // Display welcome message
  lcd.setCursor(0, 0);
  lcd.print("People Counter");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);
  
  // Clear and display initial count
  updateDisplay();
  
  Serial.println("People Counter System Ready");
}

void loop() {
  // Read sensor states (LOW = object detected for most IR sensors)
  int enterState = digitalRead(IR_ENTER);
  int exitState = digitalRead(IR_EXIT);
  
  unsigned long currentTime = millis();
  
  // Check ENTER sensor
  if (enterState == LOW && !enterSensorTriggered && 
      (currentTime - lastDebounceTime) > debounceDelay) {
    enterSensorTriggered = true;
    peopleCount++;
    lastDebounceTime = currentTime;
    
    Serial.print("Person Entered | Count: ");
    Serial.println(peopleCount);
    
    updateDisplay();
  }
  
  // Check EXIT sensor
  if (exitState == LOW && !exitSensorTriggered && 
      (currentTime - lastDebounceTime) > debounceDelay) {
    exitSensorTriggered = true;
    
    if (peopleCount > 0) {
      peopleCount--;
    }
    
    lastDebounceTime = currentTime;
    
    Serial.print("Person Exited | Count: ");
    Serial.println(peopleCount);
    
    updateDisplay();
  }
  
  // Reset trigger flags when sensor is clear
  if (enterState == HIGH) {
    enterSensorTriggered = false;
  }
  
  if (exitState == HIGH) {
    exitSensorTriggered = false;
  }
  
  delay(50); // Small delay for stability
}

void updateDisplay() {
  lcd.clear();
  
  // Line 1: Title
  lcd.setCursor(0, 0);
  lcd.print("People in Room:");
  
  // Line 2: Count (centered)
  lcd.setCursor(0, 1);
  lcd.print("Count: ");
  lcd.print(peopleCount);
  
  // Add visual indicator
  if (peopleCount == 0) {
    lcd.setCursor(14, 1);
    lcd.print("[]");
  } else {
    lcd.setCursor(14, 1);
    lcd.print("##");
  }
}