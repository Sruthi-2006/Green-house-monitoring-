#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define RELAY_PUMP 25
#define RELAY_FAN  26
#define LED_LDR    27

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);       // SDA, SCL
  lcd.begin(16, 2);
  lcd.backlight();

  pinMode(RELAY_PUMP, OUTPUT);
  pinMode(RELAY_FAN, OUTPUT);
  pinMode(LED_LDR, OUTPUT);

  // LOW-trigger relay → HIGH = OFF
  digitalWrite(RELAY_PUMP, HIGH);
  digitalWrite(RELAY_FAN, HIGH);
  digitalWrite(LED_LDR, LOW);
}

void loop() {
  Wire.requestFrom(8, 3);   // Request data from UNO

  if (Wire.available() == 3) {
    int soil = Wire.read();        // 0–100 %
    int temp = Wire.read();        // mocked / real
    int ldr  = Wire.read() * 4;    // 0–1023

    // 🔍 SERIAL MONITOR
    Serial.print("Soil: "); Serial.print(soil); Serial.print("% | ");
    Serial.print("Temp: "); Serial.print(temp); Serial.print("% | ");
    Serial.print("LDR: ");  Serial.println(ldr);

    // 📟 LCD DISPLAY
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Soil:");
    lcd.print(soil);
    lcd.print("%");

    lcd.setCursor(0, 1);
    lcd.print("Temp:");
    lcd.print(temp);
    lcd.print("%");

    // 💧 WATER PUMP CONTROL (ON when < 30%)
    if (soil < 30)
      digitalWrite(RELAY_PUMP, LOW);   // ON
    else
      digitalWrite(RELAY_PUMP, HIGH);  // OFF

    // 🌬 FAN CONTROL (ON when > 70%)
    if (temp > 70)
      digitalWrite(RELAY_FAN, LOW);    // ON
    else
      digitalWrite(RELAY_FAN, HIGH);   // OFF

    // 💡 LED CONTROL (ON when light < 500)
    if (ldr < 500)
      digitalWrite(LED_LDR, HIGH);     // ON
    else
      digitalWrite(LED_LDR, LOW);      // OFF
  }

  delay(2000);
}
