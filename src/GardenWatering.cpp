#include "GardenWatering.h"

namespace {

// False for negative numbers, zero and NAN.
bool positive(float x) { return x > 0.0f; }

}  // namespace

namespace GardenWatering {

float litres(float areaM2, float millimetres) {
  if (!positive(areaM2) || !positive(millimetres)) return 0.0f;
  return areaM2 * millimetres;
}

float afterRain(float millimetres, float rainMillimetres) {
  if (!positive(millimetres)) return 0.0f;
  if (!positive(rainMillimetres)) return millimetres;
  return rainMillimetres >= millimetres ? 0.0f : millimetres - rainMillimetres;
}

uint32_t pumpMillis(float litres, float litresPerMinute) {
  if (!positive(litres) || !positive(litresPerMinute)) return 0;
  float ms = litres / litresPerMinute * 60000.0f;
  if (ms >= 4294967040.0f) return 4294967295UL;
  return static_cast<uint32_t>(ms + 0.5f);
}

float bedVolume(float lengthM, float widthM, float depthCm) {
  if (!positive(lengthM) || !positive(widthM) || !positive(depthCm)) return 0.0f;
  return lengthM * widthM * depthCm * 10.0f;
}

float potVolume(float topCm, float bottomCm, float heightCm) {
  if (!positive(topCm) || !positive(bottomCm) || !positive(heightCm)) return 0.0f;
  return 3.14159265f * heightCm * (topCm * topCm + topCm * bottomCm + bottomCm * bottomCm) / 12000.0f;
}

}  // namespace GardenWatering

void PumpTimer::begin(uint32_t now, uint32_t duration) {
  start_ = now;
  duration_ = duration;
  on_ = duration > 0;
}

bool PumpTimer::running(uint32_t now) {
  if (on_ && static_cast<uint32_t>(now - start_) >= duration_) on_ = false;
  return on_;
}

void PumpTimer::stop() { on_ = false; }
