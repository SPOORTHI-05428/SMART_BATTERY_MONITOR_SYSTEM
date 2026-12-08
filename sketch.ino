
#include <DHT.h>

// Pin connections from the assignment PDF
#define POT_PIN       34
#define DHT_PIN       15
#define DHT_TYPE      DHT22

#define GREEN_LED     25
#define YELLOW_LED    26
#define RED_LED       27
#define BUZZER        13

DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  Serial.begin(115200);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  // Start with all outputs OFF
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  dht.begin();
}

void loop() {
  // Read battery voltage using potentiometer
  int reading = analogRead(POT_PIN);
  float voltage = (reading / 4095.0) * 15.0;

  // Read temperature from DHT22
  float temperature = dht.readTemperature();

  // If sensor reading fails, do not use invalid temperature
  if (isnan(temperature)) {
    Serial.println("DHT22 reading failed");
    delay(2000);
    return;
  }

  // Turn OFF all LEDs and buzzer before selecting a state
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  String state;

  // Check conditions in the exact order specified in the PDF
  if (temperature > 45.0) {
    state = "OVERHEAT";
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);
  }
  else if (voltage < 11.8) {
    state = "CRITICAL";
    digitalWrite(RED_LED, HIGH);
  }
  else if (voltage < 12.4) {
    state = "LOW";
    digitalWrite(YELLOW_LED, HIGH);
  }
  else {
    state = "GOOD";
    digitalWrite(GREEN_LED, HIGH);
  }

  // Print exactly in the assignment format
  Serial.printf("V=%.2f,T=%.1f,STATE=%s\n",
                voltage, temperature, state.c_str());

  delay(2000);
}
