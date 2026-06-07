#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // Adjust address if needed

const int flexPin = A0;
int flexValue = 0;
String lastGesture = "";

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("System Ready");
  delay(2000);
  lcd.clear();
}

void loop() {
  flexValue = analogRead(flexPin);
  String currentGesture = "";

  if (flexValue < 530) {
    currentGesture = "Relaxed";
  } else if (flexValue >= 530 && flexValue < 600) {
    currentGesture = "Slight Bend";
  } else {
    currentGesture = "Full Bend";
  }

  // Only update LCD if gesture has changed
  if (currentGesture != lastGesture) {
    lcd.clear();
    lcd.setCursor(0, 0);

    if (currentGesture == "Relaxed") {
      lcd.print("Hello");
    } else if (currentGesture == "Slight Bend") {
      lcd.print("Water Please");
    } else if (currentGesture == "Full Bend") {
      lcd.print("iam Hungry");
    }

    lastGesture = currentGesture;
  }

  delay(200); // Smooth refresh
}