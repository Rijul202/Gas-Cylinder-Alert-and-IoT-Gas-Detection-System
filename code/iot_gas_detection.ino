#define MQ135_PIN 34
#define BUZZER 26
#define RELAY 27

int gasValue;
int threshold = 400;

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER, OUTPUT);
  pinMode(RELAY, OUTPUT);
  digitalWrite(RELAY, LOW);
}

void loop() {
  gasValue = analogRead(MQ135_PIN);
  Serial.println(gasValue);

  if (gasValue > threshold) {
    digitalWrite(BUZZER, HIGH);
    digitalWrite(RELAY, HIGH); // Exhaust fan ON
    Serial.println("Gas Leak Detected!");
  } else {
    digitalWrite(BUZZER, LOW);
    digitalWrite(RELAY, LOW);
    Serial.println("Gas Level Normal");
  }

  delay(1000);
}
