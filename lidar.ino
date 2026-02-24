#include <SoftwareSerial.h>

SoftwareSerial lidar(0, 1); // RX, TX

byte packet[22];
int index = 0;

void setup() {
  Serial.begin(115200);
  lidar.begin(115200);
}

void loop() {

  if (lidar.available()) {
    byte incoming = lidar.read();

    if (incoming == 0xFA) {
      packet[0] = incoming;
      index = 1;

      while (index < 22) {
        if (lidar.available()) {
          packet[index++] = lidar.read();
        }
      }

      int angle = (packet[1] - 0xA0) * 4;

      for (int i = 0; i < 4; i++) {
        int offset = 4 + i * 4;
        int distance = packet[offset] | ((packet[offset + 1] & 0x3F) << 8);

        Serial.print("Angle: ");
        Serial.print(angle + i);
        Serial.print(" Distance (mm): ");
        Serial.println(distance);
      }
    }
  }
}

