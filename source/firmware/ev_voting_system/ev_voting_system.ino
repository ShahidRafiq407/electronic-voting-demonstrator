#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <EEPROM.h>

// LCD Setup (20x4 LCD ke liye size 20, 4)
LiquidCrystal_I2C lcd(0x27, 20, 4);

// Pins Definition
const int sensor1 = 2;
const int sensor2 = 3;
const int sensor3 = 4;
const int sensor4 = 5;
const int buzzerPin = 6;
const int activationButton = 7; // Push button pin 7 par
const int ignitionSwitch = 8;   // Ignition Key Switch Pin 8 par
const int resetLedPin = 9;      // Naya feature: Reset LED Pin 9 par

// Vote Counters
int vote1 = 0;
int vote2 = 0;
int vote3 = 0;
int vote4 = 0;

// System States
bool votingActive = false;

void setup() {
  // LCD Initialize
  lcd.init();
  lcd.backlight();
  
  // Pins Mode
  pinMode(sensor1, INPUT);
  pinMode(sensor2, INPUT);
  pinMode(sensor3, INPUT);
  pinMode(sensor4, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(resetLedPin, OUTPUT);
  pinMode(activationButton, INPUT_PULLUP); 
  pinMode(ignitionSwitch, INPUT_PULLUP); // Ignition switch ke liye internal pullup

  digitalWrite(resetLedPin, LOW); // Start mein LED off rahegi

  // Startup Sound
  tone(buzzerPin, 1000, 100); delay(100);
  tone(buzzerPin, 1500, 150); delay(150);

  // -------------------------------------------------------------
  // FIX: EEPROM Limit Issue Resolved. Using .get() for larger numbers
  // -------------------------------------------------------------
  EEPROM.get(0, vote1);
  EEPROM.get(4, vote2);
  EEPROM.get(8, vote3);
  EEPROM.get(12, vote4);

  // Garbage value ya empty memory protection (Default EEPROM -1 hoti hai)
  if (vote1 < 0) { vote1 = 0; EEPROM.put(0, 0); }
  if (vote2 < 0) { vote2 = 0; EEPROM.put(4, 0); }
  if (vote3 < 0) { vote3 = 0; EEPROM.put(8, 0); }
  if (vote4 < 0) { vote4 = 0; EEPROM.put(12, 0); }

  lcd.setCursor(0, 0);
  lcd.print("====================");
  lcd.setCursor(0, 1);
  lcd.print("    ARDUINO EVM     ");
  lcd.setCursor(0, 2);
  lcd.print("   SYSTEM ONLINE    "); 
  lcd.setCursor(0, 3);
  lcd.print("====================");
  delay(1500);
  lcd.clear();
  
  updateLCD(); 
}

void loop() {
  // -------------------------------------------------------------
  // 1. IGNITION SWITCH LOGIC: Chabi on hone par EEPROM reset hogi
  // -------------------------------------------------------------
  if (digitalRead(ignitionSwitch) == LOW) {
    clearEEPROMData();
  }

  // 2. Activation Button Function
  if (digitalRead(activationButton) == LOW && !votingActive) {
    votingActive = true;
    tone(buzzerPin, 1200, 200); 
    updateLCD(); // Screen ko فوراً refresh karne ke liye
    delay(400); // Debounce delay
  }

  // 3. Voting Logic
  if (votingActive) {
    int state1 = digitalRead(sensor1);
    int state2 = digitalRead(sensor2);
    int state3 = digitalRead(sensor3);
    int state4 = digitalRead(sensor4);

    if (state1 == HIGH || state2 == HIGH || state3 == HIGH || state4 == HIGH) {
      
      if (state1 == HIGH) {
        vote1++;
        EEPROM.put(0, vote1); // FIX: .put() use kiya gaya hai
        tone(buzzerPin, 500, 200);
        showVotedCandidate("Candidate 1");
      } 
      else if (state2 == HIGH) {
        vote2++;
        EEPROM.put(4, vote2);
        tone(buzzerPin, 900, 200);
        showVotedCandidate("Candidate 2");
      } 
      else if (state3 == HIGH) {
        vote3++;
        EEPROM.put(8, vote3);
        tone(buzzerPin, 1400, 200);
        showVotedCandidate("Candidate 3");
      } 
      else if (state4 == HIGH) {
        vote4++;
        EEPROM.put(12, vote4);
        tone(buzzerPin, 2000, 200);
        showVotedCandidate("Candidate 4");
      }

      votingActive = false;
      delay(1500); 
      updateLCD(); 
    }
  }
}

// -------------------------------------------------------------
// EEPROM RESET AUR LED INDICATOR LOGIC
// -------------------------------------------------------------
void clearEEPROMData() {
  digitalWrite(resetLedPin, HIGH); // FEATURE ADDED: Reset ke doran LED ON
  
  lcd.clear();
  lcd.setCursor(0, 1);
  lcd.print("  RESETTING EEPROM  ");
  lcd.setCursor(0, 2);
  lcd.print("   PLEASE WAIT...   ");
  
  // Alert sound taake pata chale data clear ho raha hai
  for(int i = 0; i < 3; i++) {
    tone(buzzerPin, 1800, 150);
    delay(250);
  }

  // Live variables ko 0 kiya
  vote1 = 0;
  vote2 = 0;
  vote3 = 0;
  vote4 = 0;

  // EEPROM memory mein securely 0 put kar diya
  EEPROM.put(0, 0);
  EEPROM.put(4, 0);
  EEPROM.put(8, 0);
  EEPROM.put(12, 0);

  votingActive = false; // System ko automatic lock karo
  
  lcd.clear();
  lcd.setCursor(0, 1);
  lcd.print("  EEPROM CLEARED!   ");
  lcd.setCursor(0, 2);
  lcd.print("  ALL VOTES ARE 0   ");
  delay(2000);
  
  updateLCD(); 

  // SAFETY LOOP: Jab tak chabi wapas locked/off nahi ki jati, system yahi rukega
  while (digitalRead(ignitionSwitch) == LOW) {
    delay(10); 
  }
  
  digitalWrite(resetLedPin, LOW); // Chabi nikalne par LED OFF
}

// -------------------------------------------------------------
// ADVANCED DISPLAY: Showing Votes, Percentages & Total
// -------------------------------------------------------------
void updateLCD() {
  // Total aur Percentages calculate kar rahe hain (Div-by-zero protection ke sath)
  int totalVotes = vote1 + vote2 + vote3 + vote4;
  int p1 = (totalVotes == 0) ? 0 : (vote1 * 100) / totalVotes;
  int p2 = (totalVotes == 0) ? 0 : (vote2 * 100) / totalVotes;
  int p3 = (totalVotes == 0) ? 0 : (vote3 * 100) / totalVotes;
  int p4 = (totalVotes == 0) ? 0 : (vote4 * 100) / totalVotes;

  lcd.clear();
  
  // Right side panel par Total aur Status show hoga, Left par Candidates
  lcd.setCursor(0, 0); lcd.print("C1:"); lcd.print(vote1); lcd.print("("); lcd.print(p1); lcd.print("%)");
  lcd.setCursor(14, 0); lcd.print("TOTAL");
  
  lcd.setCursor(0, 1); lcd.print("C2:"); lcd.print(vote2); lcd.print("("); lcd.print(p2); lcd.print("%)");
  lcd.setCursor(14, 1); lcd.print("VOTES");
  
  lcd.setCursor(0, 2); lcd.print("C3:"); lcd.print(vote3); lcd.print("("); lcd.print(p3); lcd.print("%)");
  lcd.setCursor(14, 2); lcd.print(totalVotes);
  
  lcd.setCursor(0, 3); lcd.print("C4:"); lcd.print(vote4); lcd.print("("); lcd.print(p4); lcd.print("%)");
  lcd.setCursor(13, 3);
  if(votingActive) {
    lcd.print(" OPEN  ");
  } else {
    lcd.print("LOCKED ");
  }
}

void showVotedCandidate(String name) {
  lcd.clear();
  lcd.setCursor(0, 1);
  lcd.print("   VOTE CASTED!     ");
  lcd.setCursor(0, 2);
  lcd.print("To: " + name);
}
