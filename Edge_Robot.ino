/*
  Edge Detection / Cliff Avoiding Robot
  Arduino UNO + L298N Motor Driver
  2 IR sensors detect edges/cliffs
  Robot stops, reverses, or turns when edge detected
*/

// === Pin Definitions ===
#define M1a 4
#define M1b 5
#define M2a 6
#define M2b 7
#define IR1 11
#define IR2 10

void setup() {
  pinMode(M1a, OUTPUT);
  pinMode(M1b, OUTPUT);
  pinMode(M2a, OUTPUT);
  pinMode(M2b, OUTPUT);

  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);

  Serial.begin(9600);
}

// === Motor Functions ===
void forward() {
  digitalWrite(M1a,HIGH); digitalWrite(M1b,LOW);
  digitalWrite(M2a,HIGH); digitalWrite(M2b,LOW);
}

void backward() {
  digitalWrite(M1a,LOW); digitalWrite(M1b,HIGH);
  digitalWrite(M2a,LOW); digitalWrite(M2b,HIGH);
}

void left() {
  digitalWrite(M1a,LOW); digitalWrite(M1b,HIGH);
  digitalWrite(M2a,HIGH); digitalWrite(M2b,LOW);
}

void right() {
  digitalWrite(M1a,HIGH); digitalWrite(M1b,LOW);
  digitalWrite(M2a,LOW); digitalWrite(M2b,HIGH);
}

void stopBot() {
  digitalWrite(M1a,LOW); digitalWrite(M1b,LOW);
  digitalWrite(M2a,LOW); digitalWrite(M2b,LOW);
}

// === Main Loop ===
void loop() {
  int a = digitalRead(IR1); // Edge sensor left
  int b = digitalRead(IR2); // Edge sensor right
  Serial.print(a); Serial.print(b);

  if (a == 0 && b == 0) {
    forward(); // No edge detected, move forward
    delay(100);
  }
  else if (a == 0 && b == 1) {
    stopBot(); delay(50);
    backward(); delay(200);
    right(); delay(300); // Edge on right, turn right
  }
  else if (a == 1 && b == 0) {
    stopBot(); delay(50);
    backward(); delay(200);
    left(); delay(300); // Edge on left, turn left
  }
  else {
    stopBot(); delay(50);
    backward(); delay(400);
    left(); delay(300); // Edge on both sides, reverse and turn
  }
}
