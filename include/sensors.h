#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>

// ===== VARIABEL GLOBAL SENSOR =====
extern volatile float sharedPH;
extern volatile float sharedTemp;
extern volatile bool ds18b20Connected;

#endif
