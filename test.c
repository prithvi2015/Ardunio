#include <Servo.h>
#include <SoftwareSerial.h>

// Pin Definitions
#define MQ5_PIN A0
#define FIRE_PIN 8
#define RELAY_FAN 2
#define RELAY_POWER 3
#define RELAY_FOG 4
#define RELAY_PUMP 5
#define BUZZER 6

// Servo motors
Servo windowServo;
Servo regulatorServo;
Servo doorServo;

// GSM module
SoftwareSerial sim800(7, 9); // RX, TX for GSM

void setup() {
  Serial.begin(9600);
  sim800.begin(9600);

  pinMode(FIRE_PIN, INPUT);
  pinMode(RELAY_FAN, OUTPUT);
  pinMode(RELAY_POWER, OUTPUT);
  pinMode(RELAY_FOG, OUTPUT);
  pinMode(RELAY_PUMP, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  windowServo.attach(10);
  regulatorServo.attach(11);
  doorServo.attach(12);

  // Initial State
  digitalWrite(RELAY_FAN, LOW);
  digitalWrite(RELAY_POWER, HIGH); // Main power ON
  digitalWrite(RELAY_FOG, LOW);
  digitalWrite(RELAY_PUMP, LOW);
  digitalWrite(BUZZER, LOW);
}

void sendAlert(String msg, String number) {
  sim800.println("AT+CMGF=1"); 
  delay(1000);
  sim800.println("AT+CMGS=\"" + number + "\"");
  delay(1000);
  sim800.println(msg);
  sim800.write(26); // CTRL+Z to send
  delay(1000);
}

void loop() {
  int gasValue = analogRead(MQ5_PIN);
  int fire = digitalRead(FIRE_PIN);

  // GAS LEAK DETECTION
  if (gasValue > 400) {
    digitalWrite(RELAY_FAN, HIGH); // Turn ON fan
    windowServo.write(90);        // Open window
    regulatorServo.write(0);      // Close regulator
    digitalWrite(RELAY_POWER, LOW); // Cut power
    digitalWrite(BUZZER, HIGH);   // Alarm ON

    sendAlert("⚠️ Gas Leak Detected! Take Action!", "+91XXXXXXXXXX");
    sendAlert("⚠️ Gas Leak Alert - Calling Fire Dept.", "+91XXXXXXXXXX");
  }

  // FIRE DETECTION
  if (fire == HIGH) {
    digitalWrite(RELAY_PUMP, HIGH); // Fire pump ON
    digitalWrite(RELAY_FOG, HIGH);  // Fog ON
    doorServo.write(0);             // Open door
    digitalWrite(BUZZER, HIGH);     // Alarm ON

    sendAlert("🔥 Fire Detected at Home!", "+91XXXXXXXXXX");
    sendAlert("🔥 Fire Emergency - Call Fire Brigade!", "+91XXXXXXXXXX");
  }

  delay(500);
}
