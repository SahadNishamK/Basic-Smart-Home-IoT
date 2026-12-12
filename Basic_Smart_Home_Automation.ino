#define BLYNK_TEMPLATE_ID "Your BLYNK Template ID HERE"
#define BLYNK_TEMPLATE_NAME "Your BLYNK Template Name HERE"
#define BLYNK_AUTH_TOKEN "Paste your BLYNK AUTH TOCKEN HERE"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// WiFi credentials
char ssid[] = "Your WiFi SSID HERE";
char pass[] = "Your WiFi Password HERE";

// LED pins
#define LED1 2
#define LED2 5
#define LED3 18
#define LED4 19

// Switch pins
#define SW1 4
#define SW2 16
#define SW3 17
#define SW4 21

bool ledState[4] = {LOW, LOW, LOW, LOW};
bool lastSwitchState[4] = {HIGH, HIGH, HIGH, HIGH};

void setup()
{
  Serial.begin(115200);

  // LED setup
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  pinMode(LED4, OUTPUT);

  // Switch setup
  pinMode(SW1, INPUT_PULLUP);
  pinMode(SW2, INPUT_PULLUP);
  pinMode(SW3, INPUT_PULLUP);
  pinMode(SW4, INPUT_PULLUP);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

// -------- BLYNK CONTROL --------
BLYNK_WRITE(V0)
{
  ledState[0] = param.asInt();
  digitalWrite(LED1, !ledState[0]);
}

BLYNK_WRITE(V1)
{
  ledState[1] = param.asInt();
  digitalWrite(LED2, !ledState[1]);
}

BLYNK_WRITE(V2)
{
  ledState[2] = param.asInt();
  digitalWrite(LED3, !ledState[2]);
}

BLYNK_WRITE(V3)
{
  ledState[3] = param.asInt();
  digitalWrite(LED4, !ledState[3]);
}

// -------- LOOP --------
void loop()
{
  Blynk.run();

  handleSwitch(0, SW1, LED1, V0);
  handleSwitch(1, SW2, LED2, V1);
  handleSwitch(2, SW3, LED3, V2);
  handleSwitch(3, SW4, LED4, V3);
}

// -------- FUNCTION --------
void handleSwitch(int index, int switchPin, int ledPin, int virtualPin)
{
  bool currentState = digitalRead(switchPin);

  if (currentState != lastSwitchState[index])
  {
    if (currentState == LOW)
      ledState[index] = HIGH;
    else
      ledState[index] = LOW;

    digitalWrite(ledPin, !ledState[index]);
    Blynk.virtualWrite(virtualPin, ledState[index]);

    delay(50); // debounce
  }

  lastSwitchState[index] = currentState;
}