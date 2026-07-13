// ============================================================
// Digital Security System – Task 1: Password Lock
// Soft Nexis Technology | Embedded Systems Internship
// Intern Name: AHAMED KABEER PH
// Intern ID : SN1001774
// ============================================================
#include <Keypad.h>
#include <LiquidCrystal.h>

// --- LCD pin connections ---
// LiquidCrystal(RS, EN, D4, D5, D6, D7)
LiquidCrystal lcd(10, 11, A0, A1, A2, A3);
// --- Keypad setup ---
const byte ROWS = 4; // 4 rows on keypad
const byte COLS = 4; // 4 columns on keypad
// Key layout matching physical keypad
char keys[ROWS][COLS] = {
{'1','2','3','A'},
{'4','5','6','B'},
{'7','8','9','C'},
{'*','0','#','D'}
};
// Row and Column pin connections to Arduino
byte rowPins[ROWS] = {2, 3, 4, 5};
byte colPins[COLS] = {6, 7, 8, 9};
// Create Keypad object
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);
// --- LED Pins ---
const int BLUE_LED = 12;
const int RED_LED = A4;
// --- Secret Password ---
// Change this to your own 4-digit PIN!
const String CORRECT_PASSWORD = "2471";
String enteredPassword = ""; // Stores what user has typed
void setup() {
lcd.begin(16, 2); // Initialize 16-column, 2-row LCD
pinMode(BLUE_LED, OUTPUT);
pinMode(RED_LED, OUTPUT);
// Welcome screen
lcd.setCursor(0, 0); lcd.print(" Soft Nexis Co.");
lcd.setCursor(0, 1); lcd.print(" Security System");
delay(2500);
lcd.clear();
showReadyScreen();
}
void showReadyScreen() {
lcd.clear();
lcd.setCursor(0, 0); lcd.print("Enter PIN:");
lcd.setCursor(0, 1); lcd.print("Press # to Enter");
}
void loop() {
char key = keypad.getKey(); // Get pressed key (or NO_KEY)
if (key != NO_KEY) { // A key was pressed
if (key == '#') {
// ENTER pressed → Check password
checkPassword();
}
else if (key == '*') {
// CLEAR pressed → Reset input
enteredPassword = "";
showReadyScreen();
}
else if (enteredPassword.length() < 4) {
// Add digit to entered password (max 4 digits)
enteredPassword += key;
// Show asterisk on LCD for each digit typed
lcd.setCursor(0, 0); lcd.print("PIN: ");
for (int i = 0; i < enteredPassword.length(); i++) {
lcd.print("*");
}
}
}
}
void checkPassword() {
if (enteredPassword == CORRECT_PASSWORD) {
// --- CORRECT PASSWORD ---
lcd.clear();
lcd.setCursor(0, 0); lcd.print(" ACCESS GRANTED");
lcd.setCursor(0, 1); lcd.print(" Welcome! :) ");
digitalWrite(BLUE_LED, HIGH); // Green LED ON
delay(3000);
digitalWrite(BLUE_LED, LOW);
}
else {
// --- WRONG PASSWORD ---
lcd.clear();
lcd.setCursor(0, 0); lcd.print(" ACCESS DENIED ");
lcd.setCursor(0, 1); lcd.print(" Wrong PIN! :( ");
// Flash red LED 3 times
for (int i = 0; i < 3; i++) {
digitalWrite(RED_LED, HIGH); delay(300);
digitalWrite(RED_LED, LOW); delay(300);
}
}
// Reset for next attempt
enteredPassword = "";
delay(500);
showReadyScreen();
}