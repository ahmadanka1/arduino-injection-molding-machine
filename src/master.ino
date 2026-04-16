#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
const byte ROWS = 4;
const byte COLS = 4;
char hexaKeys[ROWS][COLS] = {
  { '1', '2', '3', 'A' },
  { '4', '5', '6', 'B' },
  { '7', '8', '9', 'C' },
  { '*', '0', '#', 'D' }
};
byte rowPins[ROWS] = { 9, 8, 7, 6 };
byte colPins[COLS] = { 5, 4, 3, 2 };
Keypad customKeypad = Keypad(makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);
void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
}

void loop() {

  bool access = access_func();
  int mode = chooseMode();
  if (mode == 1) {
    while (access) {
      nbOfParts();
      while (printwaiting())
        delay(1000);
    }
  } else if (mode == 2) {
    lcd.clear();
    lcd.print("maintainance");
    //to be implemented in the future
    while (1)
      ;
  }
}
bool access_func() {
  char pass_input[4];
  char true_pass[] = "1234";
  bool access = false;
  int i = 0;
  delay(1000);
  lcd.setCursor(4, 0);
  lcd.print("Welcome!");
  delay(2000);

  do {
    if (i == 0) {

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Enter code:");
    }
    char input_char = customKeypad.getKey();
    if (input_char) {
      if (i < 4) {
        lcd.print("*");
        pass_input[i] = input_char;
        i++;
      }
    }
    if (i == 4) {
      i = 0;
      bool allMatch = true;
      for (int j = 0; j < 4; j++) {
        if (pass_input[j] != true_pass[j]) {
          allMatch = false;
          break;
        }
      }
      if (allMatch) {
        access = true;
        lcd.clear();
        lcd.print("Access approved!");
      } else {
        delay(500);
        lcd.clear();
        lcd.print("Wrong Code!");  // Display error message
        delay(1000);
        i = 0;
      }
    }

  } while (!access);
  return access;
}

int chooseMode() {
  char pressedKey;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Choose Mode:");
  delay(1000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("1. Activate");
  lcd.setCursor(0, 1);
  lcd.print("2. Maintainance");

  while (1) {
    pressedKey = customKeypad.getKey();  // Function to get pressed key
    if (pressedKey) {
      break;
    }
  }

  if (pressedKey == '1') {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Mode 1 Selected");
    delay(1000);  // Optional: Show selection for 1 second
    return 1;
  } else if (pressedKey == '2') {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Mode 2 Selected");
    delay(1000);  // Optional: Show selection for 1 second
    return 2;
  } else {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Invalid Input!");
    delay(1000);  // Optional: Show error message for 1 second
  }
  return 0;  // No valid mode chosen
}
int nbOfParts() {
  int nb;
  char pressedKey;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter number of");
  lcd.setCursor(0, 1);
  lcd.print("parts to print: ");
  delay(1000);
  while (1) {
    lcd.clear();
    lcd.setCursor(0, 0);

    pressedKey = customKeypad.getKey();  // Function to get pressed key
    if (pressedKey && isDigit(pressedKey)) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(pressedKey);
      lcd.setCursor(2, 0);
      lcd.print("parts to print");
      String s = "";
      delay(1000);
      Serial.println(pressedKey);
      break;
    }
  }
}
int sizeOfPart() {
  int nb;
  char pressedKey;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter size of");
  lcd.setCursor(0, 1);
  lcd.print("part ");

  while (1) {
    lcd.clear();
    lcd.setCursor(0, 0);
    pressedKey = customKeypad.getKey();  // Function to get pressed key
    if (pressedKey) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(pressedKey);
      lcd.setCursor(2, 0);
      lcd.print("parts to print");
      nb = pressedKey - '0';
      Serial.print(nb);
      break;
    }
  }
}
bool printwaiting() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Please wait");
  while (Serial.parseInt() != -1) {
    lcd.setCursor(12, 0);
    for (int p = 0; p < 3; p++)
      lcd.print(".");
    delay(10);
  }
  return true;
}