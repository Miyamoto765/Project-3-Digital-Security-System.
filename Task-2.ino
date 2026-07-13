// ============================================================
// Digital Security System – Password Lock + PIR Motion Alarm
// Soft Nexis Technology | Combined Task
// Intern Name: AHAMED KABEER PH
// Intern ID : SN1001774
// ============================================================

#include <Keypad.h>
#include <LiquidCrystal.h>

// ---------------- LCD ----------------
LiquidCrystal lcd(10, 11, A0, A1, A2, A3);

// ---------------- Keypad ----------------
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {2,3,4,5};
byte colPins[COLS] = {6,7,8,9};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// ---------------- Pins ----------------
const int GREEN_LED = 12;
const int RED_LED   = 13;
const int PIR_PIN   = A5;
const int BUZZER    = A4;

// ---------------- Password ----------------
const String PASSWORD = "1234";
String enteredPassword = "";

// ---------------- Alarm ----------------
bool alarmActive = false;

void showReadyScreen() {
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("SYSTEM ARMED");
  lcd.setCursor(0,1);
  lcd.print("Enter PIN/#");
  digitalWrite(GREEN_LED,HIGH);
  digitalWrite(RED_LED,LOW);
}

void triggerAlarm() {
  alarmActive = true;
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("!! INTRUDER !!");
  lcd.setCursor(0,1);
  lcd.print("PIN + #");
}

void stopAlarm() {
  alarmActive = false;
  noTone(BUZZER);

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);

  enteredPassword = "";

  lcd.clear();

  for (int i = 10; i > 0; i--) {
    lcd.setCursor(0, 0);
    lcd.print("ACCESS GRANTED");

    lcd.setCursor(0, 1);
    lcd.print("Arming in ");
    lcd.print(i);
    lcd.print("s   ");

    delay(1000);
  }

  showReadyScreen();
}

void setup() {
  lcd.begin(16,2);

  pinMode(GREEN_LED,OUTPUT);
  pinMode(RED_LED,OUTPUT);
  pinMode(PIR_PIN,INPUT);
  pinMode(BUZZER,OUTPUT);

  Serial.begin(9600);

  lcd.print(" Soft Nexis Co.");
  lcd.setCursor(0,1);
  lcd.print("Security System");
  delay(2500);

  showReadyScreen();
}

void loop() {

  if (!alarmActive && digitalRead(PIR_PIN)==HIGH) {
    Serial.println("Motion Detected!");
    triggerAlarm();
  }

  if (alarmActive) {
    digitalWrite(GREEN_LED,LOW);
    digitalWrite(RED_LED,!digitalRead(RED_LED));
    tone(BUZZER,1000);
    delay(150);

    char key = keypad.getKey();

    if(key!=NO_KEY){

      if(key=='*'){
        enteredPassword="";
      }
      else if(key=='#'){
        if(enteredPassword==PASSWORD){
          stopAlarm();
        }else{
          enteredPassword="";
          lcd.setCursor(0,1);
          lcd.print("Wrong PIN     ");
          delay(1000);
          lcd.setCursor(0,1);
          lcd.print("PIN + #       ");
        }
      }
      else if(enteredPassword.length()<4){
        enteredPassword+=key;
        lcd.setCursor(8,1);
        for(int i=0;i<enteredPassword.length();i++) lcd.print("*");
      }
    }
    return;
  }

  char key = keypad.getKey();

  if(key!=NO_KEY){

    if(key=='*'){
      enteredPassword="";
      showReadyScreen();
    }

    else if(key=='#'){

      lcd.clear();

      if(enteredPassword==PASSWORD){
        lcd.print("ACCESS GRANTED");
        lcd.setCursor(0,1);
        lcd.print("Welcome!");
        digitalWrite(GREEN_LED,HIGH);
        delay(3000);
      }
      else{
        lcd.print("ACCESS DENIED");
        lcd.setCursor(0,1);
        lcd.print("Wrong PIN");
        for(int i=0;i<3;i++){
          digitalWrite(RED_LED,HIGH);
          delay(300);
          digitalWrite(RED_LED,LOW);
          delay(300);
        }
      }

      enteredPassword="";
      showReadyScreen();
    }

    else if(enteredPassword.length()<4){
      enteredPassword+=key;
      lcd.setCursor(0,1);
      lcd.print("PIN:");
      for(int i=0;i<enteredPassword.length();i++) lcd.print("*");
    }
  }
}
