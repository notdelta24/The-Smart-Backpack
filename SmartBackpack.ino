#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ThreeWire.h>
#include <RtcDS1302.h> // Include the RtcDS1302 library
#include <toneAC.h> // Include the toneAC library for buzzer control
#include <MFRC522.h> // Include the MFRC522 library for RFID
#include <Arduino.h>
// Define the pin numbers for the DS1302 RTC module
const int rtcClockPin = 4;
const int rtcDataPin = 5;
const int rtcRstPin = 6;
byte book1UID[] = {0xA3, 0xAC, 0x82, 0xA9};
byte book2UID[] = {0xB3, 0x52, 0x22, 0x96};
byte book3UID[] = {0x33, 0xC9, 0x94, 0xA9};
char book1Scanned, book2Scanned, book3Scanned;
char bookString[3][20] = {"Textbook", "Binder", "Pencil Case"};
char bookStringMis[3][20] = {"Textbook MISSING", "Binder MISSING",
"Pencil Case MISSING"};
// Define the pin numbers for the buzzer and LED
const int buzzerPin = 2;
const int ledPin = 3;
// Define the analog pin numbers for the buttons
const int button1Pin = A2;
const int button2Pin = A0;
const int button3Pin = A1;
const int button4Pin = A3;
const int button5Pin = 8;
// Define the RFID reader pins
const int rfidSSPin = 10;
const int rfidRstPin = 9;
// Create an instance of the MFRC522 RFID reader
MFRC522 rfid(rfidSSPin, rfidRstPin);
uint8_t alarmHour = 0;
uint8_t alarmMin = 0;
uint8_t alarmSet = 0;
uint8_t alarmMenu = 0;
uint8_t alarmActive = 0;
int scannedBooks = 0;
int missingBooks = 3;
char datestring[20];
char onOffString[2][3] = {"OFF", "ON"};//array of 2 strings with max 3
chars: index 0=OFF, index 1=ON
// LCD module initialization
LiquidCrystal_I2C lcd(0x27, 16, 4); // Adjust the number of rows to 4
// DS1302 RTC module initialization
//RtcDS1302<rtcClockPin, rtcDataPin, rtcRstPin> rtc (RtcDS1302Modue);
ThreeWire myWire(5,4,6); // IO, SCLK, CE
RtcDS1302<ThreeWire> Rtc(myWire);
void setup() {
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("The Smart Backpack");
  lcd.setCursor(0, 1);
  lcd.print("By RFID Industries");
  lcd.setCursor(0, 2);
  lcd.print("MAY 2023 CIJE");
   lcd.setCursor(0, 3);
  lcd.print("VERSION 1.0");
  delay(5000);
  lcd.clear();
  book1Scanned = 0;
  book2Scanned = 0;
  book3Scanned = 0;
  Rtc.Begin(); // Initialize the DS1302 module
  RtcDateTime compiled = RtcDateTime(__DATE__, __TIME__);
  Rtc.SetDateTime(compiled);
  pinMode(button1Pin, INPUT);//_PULLUP);
  pinMode(button2Pin, INPUT);//_PULLUP);
  pinMode(button3Pin, INPUT);//_PULLUP);
  pinMode(button4Pin, INPUT);//_PULLUP);
  pinMode(button5Pin, INPUT);//_PULLUP);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  SPI.begin(); // Initialize SPI bus for RFID
  rfid.PCD_Init(); // Initialize RFID reader
}
#define countof(a) (sizeof(a) / sizeof(a[0]))
void loop() {
  RtcDateTime now = Rtc.GetDateTime();
  // Button code to set alarm time
  if (analogRead(button1Pin) >= 200 && alarmActive == 0) { // -1 minute
    if (alarmMin == 0)
      alarmMin = 59;
    else
      alarmMin = alarmMin - 1;
    snprintf_P(datestring,
            countof(datestring),
            PSTR("Alarm: %02u:%02u"),
            alarmHour, alarmMin );
    lcd.setCursor(0, 1);
    lcd.print("                    ");
    lcd.setCursor(0, 1);
    lcd.print(datestring);
    delay(100); // prevents numbers changing too fast
    alarmMenu = 1;
  }
  if (analogRead(button2Pin) >= 200 && alarmActive == 0) { // +1 minute
    if (alarmMin == 59)
      alarmMin = 0;
    else
      alarmMin = alarmMin + 1;
    snprintf_P(datestring,
            countof(datestring),
            PSTR("Alarm: %02u:%02u"),
            alarmHour, alarmMin );
    lcd.setCursor(0, 1);
    lcd.print("                    ");
    lcd.setCursor(0, 1);
    lcd.print(datestring);
    delay(100); // prevents numbers changing too fast
    alarmMenu = 1;
  }
   if (analogRead(button3Pin) >= 200 && alarmActive == 0) { // -1 hour
    if (alarmHour == 0)
      alarmHour = 23;
    else
      alarmHour = alarmHour - 1;
    snprintf_P(datestring,
            countof(datestring),
            PSTR("Alarm: %02u:%02u"),
            alarmHour, alarmMin );
    lcd.setCursor(0, 1);
    lcd.print("                    ");
    lcd.setCursor(0, 1);
    lcd.print(datestring);
    delay(100); // prevents numbers changing too fast
    alarmMenu = 1;
  }
  if (analogRead(button4Pin) >= 200 && alarmActive == 0) { // +1 hour
    if (alarmHour == 23)
      alarmHour = 0;
    else
      alarmHour = alarmHour + 1;
    snprintf_P(datestring,
            countof(datestring),
            PSTR("Alarm: %02u:%02u"),
            alarmHour, alarmMin );
    lcd.setCursor(0, 1);
    lcd.print("                    ");
    lcd.setCursor(0, 1);
    lcd.print(datestring);
    delay(100); // prevents numbers changing too fast
    alarmMenu = 1;
  }
  if (digitalRead(button5Pin)) { // Turn off the alarm
    if (alarmActive)
      alarmSet = 0;
    else
      alarmSet = 1;
    alarmActive = 0;
    toneAC(buzzerPin, 0); // Stop the alarm sound
    digitalWrite(ledPin, LOW); // Turn off the LED
    delay(100); // prevents numbers changing too fast
    //lcd.setCursor(0, 1);
    //lcd.print("                    ");
    lcd.clear();
    alarmMenu = 0;
  }
// RFID scanning
  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial() &&
alarmActive == 0) {
    MFRC522::Uid uid = rfid.uid;
/*
    snprintf_P(datestring,
            countof(datestring),
            PSTR("%04X %04X %04X %04X"),
            uid.uidByte[0], uid.uidByte[1], uid.uidByte[2], uid.uidByte[3] );
    lcd.setCursor(0, 0);
    lcd.print("                    ");
    lcd.print(datestring);
    delay(500);*/
    // Compare the scanned UID with known book UIDs
    if (memcmp(uid.uidByte, book1UID, uid.size) == 0 && book1Scanned == 0) {
      book1Scanned = 1;
      scannedBooks++;
      missingBooks--;
      lcd.setCursor(0, 0);
      lcd.print("                    ");
      lcd.setCursor(0, 0);
      lcd.print(bookString[0]);
      delay(2000);
      lcd.setCursor(0, 0);
      lcd.print("                    ");
    }
    else if (memcmp(uid.uidByte, book1UID, uid.size) == 0 &&
book1Scanned == 1) {
      book1Scanned = 0;
      missingBooks++;
      scannedBooks--;
      lcd.setCursor(0, 0);
      lcd.print("                    ");
      lcd.setCursor(0, 0);
      lcd.print(bookStringMis[0]);
      delay(2000);
      lcd.setCursor(0, 0);
      lcd.print("                    ");
    }
    // Compare the scanned UID with known book UIDs
    if (memcmp(uid.uidByte, book2UID, uid.size) == 0 && book2Scanned == 0) {
      book2Scanned = 1;
      scannedBooks++;
      missingBooks--;
      lcd.setCursor(0, 0);
      lcd.print("                    ");
      lcd.setCursor(0, 0);
      lcd.print(bookString[1]);
      delay(2000);
      lcd.setCursor(0, 0);
      lcd.print("                    ");
    }
    else if (memcmp(uid.uidByte, book2UID, uid.size) == 0 &&
book2Scanned == 1) {
      book2Scanned = 0;
      missingBooks++;
      scannedBooks--;
      lcd.setCursor(0, 0);
      lcd.print("                    ");
      lcd.setCursor(0, 0);
      lcd.print(bookStringMis[1]);
      delay(2000);
      lcd.setCursor(0, 0);
      lcd.print("                    ");
    }
    // Compare the scanned UID with known book UIDs
    if (memcmp(uid.uidByte, book3UID, uid.size) == 0 && book3Scanned == 0) {
      book3Scanned = 1;
      scannedBooks++;
      missingBooks--;
      lcd.setCursor(0, 0);
      lcd.print("                    ");
      lcd.setCursor(0, 0);
      lcd.print(bookString[2]);
      delay(2000);
      lcd.setCursor(0, 0);
      lcd.print("                    ");
    }
    else if (memcmp(uid.uidByte, book3UID, uid.size) == 0 &&
book3Scanned == 1) {
      book3Scanned = 0;
      missingBooks++;
      scannedBooks--;
      lcd.setCursor(0, 0);
      lcd.print("                    ");
      lcd.setCursor(0, 0);
      lcd.print(bookStringMis[2]);
      delay(2000);
      lcd.setCursor(0, 0);
      lcd.print("                    ");
    }
    rfid.PICC_HaltA();  // Halt PICC communication
    rfid.PCD_StopCrypto1(); // Stop encryption on PCD
  }
  //RtcDateTime now = Rtc.GetDateTime();
  // Update LCD display
  if (alarmActive == 0) {
    snprintf_P(datestring,
            countof(datestring),
            PSTR("Date: %04u-%02u-%02u"),
            now.Year(),
            now.Month(),
            now.Day() );
    lcd.setCursor(0, 0);
    //lcd.print("                    ");
    lcd.print(datestring); // Display the current date
  }
  if (alarmMenu == 0 && alarmActive == 0) {
    if (alarmSet)
      snprintf_P(datestring,
            countof(datestring),
            PSTR("Time: %02u:%02u:%02u ON"),
            now.Hour(),
            now.Minute(),
            now.Second() );
    else
      snprintf_P(datestring,
            countof(datestring),
            PSTR("Time: %02u:%02u:%02u OFF"),
            now.Hour(),
            now.Minute(),
            now.Second() );
    lcd.setCursor(0, 1);
    //lcd.print("                    ");
    lcd.print(datestring); // Display the current time
  }
  if (alarmActive == 0) {
    lcd.setCursor(0, 2);
    lcd.print("Scanned books: ");
    lcd.print(scannedBooks);
    lcd.setCursor(0, 3);
    lcd.print("Missing books: ");
    lcd.print(missingBooks);
  }
  // Check if the alarm should be triggered
  if (alarmSet && now.Hour() == alarmHour && now.Minute() == alarmMin
&& missingBooks > 0 && alarmActive == 0) {
    alarmActive = 1;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Missing Books: ");
    if (book1Scanned == 0){
    lcd.setCursor(0, 1);
    lcd.print(bookStringMis[0]);
    }
    if (book2Scanned == 0){
      lcd.setCursor(0, 2);
      lcd.print(bookStringMis[1]);
    }
    if (book3Scanned == 0){
      lcd.setCursor(0, 3);
      lcd.print(bookStringMis[2]);
    }
  }
  if (alarmActive) {
    tone(buzzerPin, 2500, 500);// Start the alarm sound
    delay(30);        // ...for 50 milliseconds
    noTone(buzzerPin);     // Stop sound...
    delay(30);
    digitalWrite(ledPin, HIGH); // Turn on the LED
    delay(30);
    digitalWrite(ledPin, LOW);
    delay(30);
  }
  else {
    noTone(buzzerPin);     // Stop sound...
    digitalWrite(ledPin, LOW);
  }
}
