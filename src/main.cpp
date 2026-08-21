#include <Arduino.h>

// put function declarations here:

// the setup function runs once when you press reset or power the board
void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println();
  Serial.println("Project Tramuntana");
  Serial.println("ESP32-C3 online");

}

// the loop function runs over and over again forever
void loop() {
  Serial.println("Tramuntana heartbeat");
    delay(2000);
}

