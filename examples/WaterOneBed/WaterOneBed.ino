// Waters one raised bed once after a reset. Connect the pump through a relay
// or a MOSFET, never straight to the pin.
#include <GardenWatering.h>

const uint8_t PUMP_PIN = 7;

const float BED_M2 = 2.4 * 1.2;    // bed size, m2
const float WANTED_MM = 10;        // water wanted, mm
const float RAIN_MM = 3;           // rain already measured, mm
const float PUMP_L_PER_MIN = 6;    // measure it with a bucket and a watch

PumpTimer pump;

void setup() {
  Serial.begin(115200);
  pinMode(PUMP_PIN, OUTPUT);

  float mm = GardenWatering::afterRain(WANTED_MM, RAIN_MM);
  float litres = GardenWatering::litres(BED_M2, mm);
  uint32_t duration = GardenWatering::pumpMillis(litres, PUMP_L_PER_MIN);

  Serial.print(litres);
  Serial.print(F(" litres, pump runs for "));
  Serial.print(duration / 1000);
  Serial.println(F(" s"));

  pump.begin(millis(), duration);
}

void loop() {
  digitalWrite(PUMP_PIN, pump.running(millis()) ? HIGH : LOW);
}
