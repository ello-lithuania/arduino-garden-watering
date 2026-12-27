#ifndef GARDEN_WATERING_H
#define GARDEN_WATERING_H

#include <stdint.h>

namespace GardenWatering {

// Litres needed to put millimetres of water on an area. 1 mm on 1 m2 is 1 litre.
// 0 when a value is negative or not a number.
float litres(float areaM2, float millimetres);

// Millimetres still needed after rain, never below 0.
float afterRain(float millimetres, float rainMillimetres);

// How long a pump has to run to give the litres, in milliseconds.
// 0 when there is nothing to pump or the flow is not above zero.
uint32_t pumpMillis(float litres, float litresPerMinute);

// Soil in a rectangular bed, litres.
float bedVolume(float lengthM, float widthM, float depthCm);

// Soil in a round pot that narrows towards the bottom, litres.
float potVolume(float topCm, float bottomCm, float heightCm);

}  // namespace GardenWatering

// Tells when to switch a pump off, without delay(). Safe when millis() rolls over.
class PumpTimer {
 public:
  void begin(uint32_t now, uint32_t duration);
  bool running(uint32_t now);
  void stop();

 private:
  uint32_t start_ = 0;
  uint32_t duration_ = 0;
  bool on_ = false;
};

#endif
