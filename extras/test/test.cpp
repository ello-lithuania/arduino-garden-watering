#include "GardenWatering.h"
#include "check.h"
using namespace GardenWatering;
int main() {
  NEAR(litres(2.88f, 7), 20.16, 1e-3); CHECK(litres(-1, 5) == 0); CHECK(litres(NAN, 5) == 0);
  CHECK(afterRain(10, 3) == 7); CHECK(afterRain(10, 12) == 0); CHECK(afterRain(10, NAN) == 10); CHECK(afterRain(-1, 0) == 0);
  CHECK(pumpMillis(6, 6) == 60000); CHECK(pumpMillis(1, 0) == 0); CHECK(pumpMillis(1e12f, 1) == 4294967295u);
  NEAR(bedVolume(2.4f, 1.2f, 30), 864, 0.01);
  NEAR(potVolume(30, 30, 30), 21.2058, 0.001); NEAR(potVolume(30, 20, 25), 12.4355, 0.001);
  PumpTimer p; CHECK(!p.running(0)); p.begin(0xFFFFFF00u, 1000); CHECK(p.running(0xFFFFFF00u)); CHECK(p.running(500)); CHECK(!p.running(744)); CHECK(!p.running(745));
  p.begin(5, 100); p.stop(); CHECK(!p.running(6)); p.begin(5, 0); CHECK(!p.running(5));
  DONE;
}
