// BEFORE: pedestrian crossing, the way it often arrives from a client.
// It "works", but the button is only read once every ~5 seconds,
// so most presses are missed. Everything blocks on delay().

int r = 13;
int y = 12;
int g = 11;
int w = 10;
int b = 2;
int bz = 8;

void setup() {
  pinMode(r, OUTPUT);
  pinMode(y, OUTPUT);
  pinMode(g, OUTPUT);
  pinMode(w, OUTPUT);
  pinMode(b, INPUT_PULLUP);
  pinMode(bz, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  digitalWrite(g, HIGH);
  digitalWrite(r, LOW);
  digitalWrite(y, LOW);
  digitalWrite(w, LOW);
  delay(5000);

  if (digitalRead(b) == LOW) {          // only checked right here
    Serial.println("button");
    digitalWrite(g, LOW);
    digitalWrite(y, HIGH);
    delay(2000);
    digitalWrite(y, LOW);
    digitalWrite(r, HIGH);
    digitalWrite(w, HIGH);
    for (int i = 0; i < 10; i++) {
      tone(bz, 1000);
      delay(250);
      noTone(bz);
      delay(250);
    }
    digitalWrite(w, LOW);
    delay(1500);
  }
}
