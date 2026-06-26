#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 20, 4);

#define GREEN_LED A3
#define BUZZER A2
#define RED_LED A1

#define REMOVE_BTN 5  // Remove item button (pull-down resistor)
#define SMS_BTN 6     // SMS button (direct to GND)

char input[13];        // RFID buffer

int p1 = 0, p2 = 0, p3 = 0; // product counters
double total = 0;
int count_prod = 0;

bool removeMode = false; // waiting for item to remove

// -----------------------
// Buzzer feedback
// -----------------------
void beepOnce(int duration = 200) {
  digitalWrite(BUZZER, HIGH);
  digitalWrite(RED_LED, HIGH);
  delay(duration);
  digitalWrite(BUZZER, LOW);
  digitalWrite(RED_LED, LOW);
}

// -----------------------
// Display total on LCD
// -----------------------
void showTotal() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Total Price :-");
  lcd.setCursor(0, 1);
  lcd.print(total);
}

// -----------------------
// Read RFID tag
// -----------------------
bool readRFIDTag() {
  int count = 0;
  while (Serial.available() && count < 12) {
    input[count++] = Serial.read();
    delay(5);
  }
  if (count == 12) {
    input[12] = '\0';
    return true;
  }
  return false;
}

void setup() {
  pinMode(REMOVE_BTN, INPUT);        // external pull-down resistor
  pinMode(SMS_BTN, INPUT_PULLUP);    // pressed = LOW
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(BUZZER, LOW);
  digitalWrite(RED_LED, LOW);

  lcd.init();
  lcd.backlight();
  Serial.begin(9600);

  lcd.setCursor(0, 0);
  lcd.print("AUTOMATIC BILL");
  lcd.setCursor(0, 1);
  lcd.print("SHOPPING CART");
  delay(2000);
  lcd.clear();
  lcd.print("Scan an item...");
}

void loop() {
  // ---------------- SMS button ----------------
  if (digitalRead(SMS_BTN) == LOW) {
    lcd.clear();
    lcd.print("Sending SMS...");
    beepOnce();
    // Add GSM code here if needed
    delay(1000);
    lcd.clear();
    lcd.print("SMS Sent!");
    showTotal();
    delay(2000);
    while (digitalRead(SMS_BTN) == LOW); // wait until released
  }

  // ---------------- Remove button ----------------
  if (digitalRead(REMOVE_BTN) == HIGH && !removeMode) {
    removeMode = true;
    beepOnce();
    lcd.clear();
    lcd.print("Scan item to remove");
    delay(500); // debounce
  }

  // ---------------- RFID scan ----------------
  if (Serial.available() >= 12) {
    if (!readRFIDTag()) return;

    // -------- Remove mode --------
    if (removeMode) {
      removeMode = false;
      bool removed = false;

      if (strncmp(input, "510052CB8048", 12) == 0 && p1 > 0) {
        lcd.clear();
        lcd.print("Butter Removed");
        total -= 10.0;
        p1--;
        count_prod--;
        removed = true;
      }
      else if (strncmp(input, "51004EA88730", 12) == 0 && p2 > 0) {
        lcd.clear();
        lcd.print("Chocolate Removed");
        total -= 20.0;
        p2--;
        count_prod--;
        removed = true;
      }
      else if (strncmp(input, "030234DA0F2", 12) == 0 && p3 > 0) {
        lcd.clear();
        lcd.print("Tea Removed");
        total -= 25.0;
        p3--;
        count_prod--;
        removed = true;
      }

      if (removed) beepOnce();
      else {
        lcd.clear();
        lcd.print("Not in cart!");
        beepOnce(300);
      }
      showTotal();
      memset(input, 0, sizeof(input));
      delay(500);
      return;
    }

    // -------- Add items normally --------
    bool added = false;

    if (strncmp(input, "510052CB8048", 12) == 0) {
      lcd.clear();
      lcd.print("Butter Added");
      lcd.setCursor(0, 1);
      lcd.print("Price: Rs10.00");
      p1++;
      total += 10.0;
      count_prod++;
      added = true;
    }
    else if (strncmp(input, "51004EA88730", 12) == 0) {
      lcd.clear();
      lcd.print("Chocolate Added");
      lcd.setCursor(0, 1);
      lcd.print("Price: Rs20.00");
      p2++;
      total += 20.0;
      count_prod++;
      added = true;
    }
    else if (strncmp(input, "030234DA0F2", 12) == 0) {
      lcd.clear();
      lcd.print("Tea Added");
      lcd.setCursor(0, 1);
      lcd.print("Price: Rs25.00");
      p3++;
      total += 25.0;
      count_prod++;
      added = true;
    }

    if (added) beepOnce();
    else {
      lcd.clear();
      lcd.print("Unknown Tag!");
      beepOnce(300);
    }
    showTotal();
    memset(input, 0, sizeof(input));
    delay(500);
  }
}
