// Team Helix — Blink-to-SOS & Room Controller (ESP32 + LEDs + Buzzer)

const int LED_LIGHT  = 26;  // Green LED (Room Light stand-in)
const int LED_FAN    = 27;  // Blue LED (Room Fan stand-in)
const int SOS_BUZZER = 25;  // SOS Alarm Buzzer

bool lightState = false;
bool fanState   = false;
bool sosActive  = false;

unsigned long lastBeepTime = 0;
bool buzzerOn = false;

void setup() {
  Serial.begin(115200);

  pinMode(LED_LIGHT, OUTPUT);
  pinMode(LED_FAN, OUTPUT);
  pinMode(SOS_BUZZER, OUTPUT);

  digitalWrite(LED_LIGHT, LOW);
  digitalWrite(LED_FAN, LOW);
  noTone(SOS_BUZZER);

  // --- Quick Startup Self-Test ---
  Serial.println("Team Helix — Starting LED & Buzzer Test...");

  Serial.println("1. Testing Room Light (Green LED)...");
  digitalWrite(LED_LIGHT, HIGH);
  delay(1500);
  digitalWrite(LED_LIGHT, LOW);

  Serial.println("2. Testing Room Fan (Blue LED)...");
  digitalWrite(LED_FAN, HIGH);
  delay(1500);
  digitalWrite(LED_FAN, LOW);

  Serial.println("3. Testing SOS Buzzer...");
  for (int i = 0; i < 2; i++) {
    tone(SOS_BUZZER, 1000);
    delay(250);
    noTone(SOS_BUZZER);
    delay(200);
  }

  Serial.println("\nReady! Type a command below and press Enter:");
  Serial.println("  L -> Toggle Light");
  Serial.println("  F -> Toggle Fan");
  Serial.println("  S -> Trigger SOS Alarm");
  Serial.println("  C -> Cancel SOS Alarm");
}

void loop() {
  // Listen for Serial commands (simulating blink commands from Python)
  if (Serial.available() > 0) {
    char cmd = toupper(Serial.read());

    if (cmd == 'L') {
      lightState = !lightState;
      digitalWrite(LED_LIGHT, lightState ? HIGH : LOW);
      Serial.println(lightState ? "Light: ON" : "Light: OFF");
    }
    else if (cmd == 'F') {
      fanState = !fanState;
      digitalWrite(LED_FAN, fanState ? HIGH : LOW);
      Serial.println(fanState ? "Fan: ON" : "Fan: OFF");
    }
    else if (cmd == 'S') {
      sosActive = true;
      Serial.println("SOS ALARM TRIGGERED! Type 'C' to cancel.");
    }
    else if (cmd == 'C') {
      sosActive = false;
      buzzerOn = false;
      noTone(SOS_BUZZER);
      Serial.println("SOS Alarm Cancelled.");
    }
  }

  // Non-blocking SOS beep so Light/Fan/Cancel still respond immediately
  if (sosActive && millis() - lastBeepTime >= 300) {
    lastBeepTime = millis();
    buzzerOn = !buzzerOn;
    if (buzzerOn) {
      tone(SOS_BUZZER, 1000);
    } else {
      noTone(SOS_BUZZER);
    }
  }
}