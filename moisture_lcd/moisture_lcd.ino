#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Capacitive sensors output HIGH when dry, LOW when wet (inverted).
// RAW_DRY: ADC reading in open air        → 0%  moisture
// RAW_WET: ADC reading submerged in water → 100% moisture
const int RAW_DRY = 520;  // sensor in open air — tune per unit (typical: 520–620)
const int RAW_WET = 260;  // sensor tip in water — tune per unit (typical: 240–340)

// Agronomic thresholds for loam/garden soil (VWC%)
// < 20%  → Dry     (irrigate now)
// 20-60% → Optimal
// > 60%  → Wet     (risk of overwatering)

void setup() {
    lcd.init();
    lcd.backlight();
}

void loop() {
    int raw = analogRead(A0);
    int percent = map(raw, RAW_DRY, RAW_WET, 0, 100);
    percent = constrain(percent, 0, 100);

    const char* status;
    if (percent < 20)       status = "Dry            ";
    else if (percent <= 60) status = "Optimal        ";
    else                    status = "Wet            ";

    lcd.setCursor(0, 0);
    lcd.print(status);
    lcd.setCursor(0, 1);
    lcd.print(percent);
    lcd.print("%          ");

    delay(1000);
}
