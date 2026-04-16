int m1 = 10, m2 = 11, s = 9;  //s is the transistor
int limitswitch = 7, nextpart = 8, heat = 12, buzzer = 6, fan = 13;
int pos = A0, plastic = A1;
int preheat = 1000, heattime = 1000;
int green = 4, red = 5;
int checkpoint[] = { 45, 55, 62};
int position;
int lastpart=60;
int t =1000;
void setup() {
  Serial.begin(9600);
  pinMode(m1, OUTPUT);
  pinMode(m2, OUTPUT);
  pinMode(s, OUTPUT);
  pinMode(heat, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(fan, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(red, OUTPUT);
  pinMode(limitswitch, INPUT);
  pinMode(pos, INPUT);
  pinMode(plastic, INPUT);
  pinMode(nextpart, INPUT);
  digitalWrite(m1,HIGH);
  digitalWrite(m2,HIGH);
  digitalWrite(heat,HIGH);
  digitalWrite(fan,HIGH);
}

void loop() {
  // get numbet of parts from user
  int nbOfParts;
 
  int partsMade = 0;
  while (Serial.available() == 0) {
    delay(10);
  }
  //wait for serial to read data
  if (Serial.available() > 0) {
    nbOfParts = Serial.parseInt();
    if (nbOfParts == 0) {
      Serial.println("Nullparts");
      Serial.flush();
      return;
    }
  }
  Serial.println(nbOfParts);
  Serial.flush();  //flush the serial buffer so when the loop finishes the program wait for another serial input

  //preheat
  buzz();
  digitalWrite(heat, LOW);
  delay(preheat);
  digitalWrite(heat, HIGH);

  //Initialize
  buzz();
  int position = map(analogRead(pos), 0, 1023, 100, 0);
  if (position > checkpoint[0]) {
    goBack();
    delay(t);
    
  }
  
  //make sound
  delay(t);
  buzz();
  digitalWrite(fan, LOW);
  //int lastpart = lastpart(nbrequired,size); position of refilling
  int end = 0;
  while (end < 1) {
    while (plasticlevel() && end < 1) {
      forward(1);
      while (map(analogRead(pos), 0, 1023, 100, 0) < lastpart && end < 1) {
        digitalWrite(heat, LOW);
        delay(heattime);
        digitalWrite(heat, HIGH);
        buzz();
        forward(2);



        //remove part and press button to continue + buzzer
        while (!digitalRead(nextpart)) {
          delay(200);
        }
        buzz();
        partsMade++;
        Serial.println("partsmade " + partsMade);
        if (partsMade >= nbOfParts) {
          end = 1;
        }
      }
      
      goBack();
      delay(t);
      Serial.println("reloading");
    }

    // print "refill plastic cone"

    delay(2000);
  }
  digitalWrite(fan, LOW);
  Serial.println(-1);
}


bool plasticlevel() {
  int ldrreading = analogRead(plastic);
  int ldrValue = map(ldrreading, 0, 1023, 0, 255);
  int reference = 200;
  if (ldrValue <= reference) {
    digitalWrite(green, HIGH);
    digitalWrite(red, LOW);
    return true;
  } else {
    digitalWrite(green, LOW);
    digitalWrite(red, HIGH);
    return false;
  }
}

void forward(int x) {
  int c=1;
  position = map(analogRead(pos), 0, 1023, 100, 0);
  while (position < checkpoint[x] && c) {
    analogWrite(s, 1);
    digitalWrite(m1, HIGH);
    digitalWrite(m2, LOW);
    position = map(analogRead(pos), 0, 1023, 100, 0);
    if(digitalRead(limitswitch) == HIGH && x==2){c=0;}
  }
  stop();
}

void goBack() {
  position = map(analogRead(pos), 0, 1023, 100, 0);
  while (position > checkpoint[0]) {
    analogWrite(s, 1);
    digitalWrite(m1, LOW);
    digitalWrite(m2, HIGH);
    position = map(analogRead(pos), 0, 1023, 100, 0);
  }
  stop();
}

void buzz() {
  tone(buzzer, 3000);
  delay(500);
  noTone(buzzer);
}

int lastPart(int nb) {
}
void stop() {
  analogWrite(s, 0);
  digitalWrite(m1, HIGH);
  digitalWrite(m2, HIGH);
}
