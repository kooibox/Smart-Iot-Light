#include <SoftwareSerial.h>
void setup() {
  Serial.begin(115200);
  while (!Serial) { ; }

  pinMode(11, OUTPUT);
  digitalWrite(11, HIGH);
  delay(100);

  Serial.print(F("Before SS, D11="));
  Serial.println(digitalRead(11));

  SoftwareSerial ss(10, 11);
  ss.begin(9600);
  delay(100);

  Serial.print(F("After begin, D11="));
  Serial.println(digitalRead(11));

  ss.write(0x55);
  delay(10);

  Serial.print(F("After write, D11="));
  Serial.println(digitalRead(11));

  ss.println(F("AT"));
  delay(50);

  Serial.print(F("After println, D11="));
  Serial.println(digitalRead(11));

  int count = 0;
  while (ss.available()) {
    ss.read();
    count++;
  }
  Serial.print(F("RX count: "));
  Serial.println(count);
  Serial.println(F("(0=expected, SS can't self-loopback)"));

  Serial.println(F(""));
  Serial.println(F("SS disables interrupts during TX."));
  Serial.println(F("On loopback (shorted pins), start bit is missed."));
  Serial.println(F("KNOWN limitation, NOT a bug."));
  Serial.println(F("For ESP-01: Arduino TX->ESP RX, ESP responds after,"));
  Serial.println(F("so SS receives correctly."));
  Serial.println(F("=== Done ==="));
}

void loop() {}
