// ===============================================
// Title: Body Traffic lights (FSR → lights blinking）
// Board: Nano 33 IoT 
// Green: D3,D5  
// Yellow: D6,D9  
// Red: D10,D11  
// Sensor: A0
// ===============================================

const int G1 = 3,  G2 = 5;     // Green LEDs
const int Y1 = 6,  Y2 = 9;     // Yellow LEDs
const int R1 = 10, R2 = 11;    // Red LEDs
const int FSR_PIN = A0;

// ---- Thresholds ----
int NO_PRESS = 150;   // v < 150 → OFF
int T1       = 260;  // 150 ≤ v < 260 → GREEN
int T2       = 380;  // 260 ≤ v < 380 → YELLOW; v ≥ 380 → RED

// ---- Blink speeds (ms) ----
int GREEN_MS  = 1000;  // slow
int YELLOW_MS = 500;   // medium
int RED_MS    = 200;   // fast

void setup() {
  pinMode(G1, OUTPUT); pinMode(G2, OUTPUT);
  pinMode(Y1, OUTPUT); pinMode(Y2, OUTPUT);
  pinMode(R1, OUTPUT); pinMode(R2, OUTPUT);
  allOff();

  Serial.begin(115200);
  delay(200);
}

void loop() {
  int v = analogRead(FSR_PIN);   // 0..1023
  Serial.println(v);

  if (v < NO_PRESS) {
    allOff();
    delay(50);
  }
  else if (v < T1) {
    // GREEN slow
    onlyGreen(HIGH); delay(GREEN_MS);
    onlyGreen(LOW);  delay(GREEN_MS);
  }
  else if (v < T2) {
    // YELLOW medium
    onlyYellow(HIGH); delay(YELLOW_MS);
    onlyYellow(LOW);  delay(YELLOW_MS);
  }
  else {
    // RED fast
    onlyRed(HIGH); delay(RED_MS);
    onlyRed(LOW);  delay(RED_MS);
  }
}

// ---------- helpers ----------
void allOff() {
  digitalWrite(G1, LOW); digitalWrite(G2, LOW);
  digitalWrite(Y1, LOW); digitalWrite(Y2, LOW);
  digitalWrite(R1, LOW); digitalWrite(R2, LOW);
}

void onlyGreen(int on) {
  digitalWrite(Y1, LOW); digitalWrite(Y2, LOW);
  digitalWrite(R1, LOW); digitalWrite(R2, LOW);
  digitalWrite(G1, on);  digitalWrite(G2, on);
}

void onlyYellow(int on) {
  digitalWrite(G1, LOW); digitalWrite(G2, LOW);
  digitalWrite(R1, LOW); digitalWrite(R2, LOW);
  digitalWrite(Y1, on);  digitalWrite(Y2, on);
}

void onlyRed(int on) {
  digitalWrite(G1, LOW); digitalWrite(G2, LOW);
  digitalWrite(Y1, LOW); digitalWrite(Y2, LOW);
  digitalWrite(R1, on);  digitalWrite(R2, on);
}
