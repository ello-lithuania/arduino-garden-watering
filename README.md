# GardenWatering

Water needs and pump run time for garden beds, raised beds and pots.

```cpp
#include <GardenWatering.h>

float mm = GardenWatering::afterRain(10, 3);               // 10 mm wanted, 3 mm of rain fell
float litres = GardenWatering::litres(2.88, mm);           // bed of 2.88 m2
uint32_t ms = GardenWatering::pumpMillis(litres, 6);       // pump gives 6 litres a minute
```

| Function | What it does |
|---|---|
| `litres(areaM2, millimetres)` | litres of water for an area |
| `afterRain(millimetres, rain)` | water still needed after rain |
| `pumpMillis(litres, litresPerMinute)` | how long the pump has to run |
| `bedVolume(lengthM, widthM, depthCm)` | soil in a bed, litres |
| `potVolume(topCm, bottomCm, heightCm)` | soil in a pot, litres |

`PumpTimer` says when to switch the pump off without `delay()`, also when `millis()` rolls over.

How many millimetres a plant needs depends on the soil, the plant and the weather, so the library does not guess it. Measure the flow of your pump with a bucket and a watch. If the board controls mains water, add a second way to stop it, such as a float switch.

Maintained by [Sodybai](https://sodybai.lt/), a Lithuanian garden and homestead shop.

## Install

Copy the repository into the `libraries` folder of your sketchbook, or use *Sketch > Include Library > Add .ZIP Library* in the Arduino IDE.

## License

MIT, see [LICENSE](LICENSE).
