// PC check of ROSArduinoBridge without a board. From the firmware/test folder:
//   g++ -std=c++17 -DARDUINO=100 -I. -I.. -fpermissive -w test_bridge.cpp -o /tmp/test_bridge && /tmp/test_bridge
#undef NDEBUG
#include "Arduino.h"
#include "ROSArduinoBridge/commands.h"
#include "ROSArduinoBridge/motor_driver.h"
#include "ROSArduinoBridge/encoder_driver.h"
#include "ROSArduinoBridge/ROSArduinoBridge.ino"
#include "ROSArduinoBridge/encoder_driver.ino"
#include "ROSArduinoBridge/motor_driver.ino"

std::string send(const char *s) { Serial.out = ""; Serial.in = s; loop(); return Serial.out; }
void run(int ms, const char *cmd = nullptr) {
  for (int i = 0; i < ms; i++, now++) { if (cmd && i % 33 == 0) send(cmd); loop(); }
}

int main() {
  now = 1000;
  setup();
  assert(send("e\r") == "0 0\r\n");
  assert(send("m 100 -100\r") == "OK\r\n");
  run(1000, "m 100 -100\r");                       // 100 ticks at 30 Hz for 1 s
  int l, r;
  sscanf(send("e\r").c_str(), "%d %d", &l, &r);
  assert(abs(l - 3000) <= 100 && r == -l);
  assert(pins[7] == 1 && pins[8] == 0 && pins[9] == 0 && pins[10] == 1);
  assert(pins[5] == pins[6] && pins[5] >= 90 && pins[5] < 255);
  run(100, "m 9999 9999\r");
  assert(pins[5] == 255 && pins[6] == 255);        // saturates
  send("m 0 0\r");
  assert(pins[5] == 0 && pins[6] == 0);
  run(100, "m 100 100\r");
  run(600);                                        // host gone: must stop and stay stopped
  assert(pins[5] == 0 && pins[6] == 0);
  std::string held = send("e\r");
  run(300);
  assert(send("e\r") == held && pins[5] == 0);
  puts("ok");
}
