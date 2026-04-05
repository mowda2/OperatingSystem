// user/sensor_sim.c — GreenXV6 Feature 4 demo
// Simulates three environmental sensor processes:
//   - A temperature sensor (SENSOR_TYPE_TEMP)
//   - An energy meter    (SENSOR_TYPE_ENERGY)
//   - An air quality sensor (SENSOR_TYPE_AIR)
//
// Each sensor is a forked child that writes readings every second.
// The parent runs for 15 seconds then kills the children.
// Run as: sensor_sim
// While running, open a second shell and run: sensor_read

#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// Sensor type constants (match kernel/sensoragg.h)
#define SENSOR_TYPE_TEMP    0
#define SENSOR_TYPE_ENERGY  1
#define SENSOR_TYPE_AIR     2

// Simple LCG pseudo-random generator (xv6 has no rand())
static unsigned long seed = 12345;
static int myrand(void) {
  seed = seed * 1103515245 + 12345;
  return (int)((seed >> 16) & 0x7fff);
}

int main(void) {
  printf("\n=== GreenXV6 Sensor Simulator ===\n");
  printf("Feature 4: multi-process environmental sensor aggregation\n");
  printf("Spawning 3 sensor processes. Run 'sensor_read' to see data.\n\n");

  // Fork temperature sensor
  int temp_pid = fork();
  if(temp_pid == 0) {
    seed = 111;
    printf("[TempSensor PID %d] Started. Writing temperature readings...\n", getpid());
    for(int i = 0; i < 30; i++) {
      // Simulate temperature between 18.0°C and 35.0°C (stored as tenths)
      int temp = 180 + (myrand() % 170);
      if(writesensor(SENSOR_TYPE_TEMP, temp) == 0) {
        printf("[TempSensor] %d.%d °C\n", temp/10, temp%10);
      }
      sleep(10);  // write every ~1 second
    }
    printf("[TempSensor] Done.\n");
    exit(0);
  }

  // Fork energy meter
  int energy_pid = fork();
  if(energy_pid == 0) {
    seed = 222;
    printf("[EnergyMeter PID %d] Started. Writing energy readings...\n", getpid());
    for(int i = 0; i < 30; i++) {
      // Simulate power usage between 500 mW and 3000 mW
      int mw = 500 + (myrand() % 2500);
      if(writesensor(SENSOR_TYPE_ENERGY, mw) == 0) {
        printf("[EnergyMeter] %d mW\n", mw);
      }
      sleep(10);
    }
    printf("[EnergyMeter] Done.\n");
    exit(0);
  }

  // Fork air quality sensor
  int air_pid = fork();
  if(air_pid == 0) {
    seed = 333;
    printf("[AirSensor PID %d] Started. Writing air quality readings...\n", getpid());
    for(int i = 0; i < 30; i++) {
      // Simulate AQI between 0 (good) and 150 (unhealthy for sensitive groups)
      int aqi = myrand() % 150;
      if(writesensor(SENSOR_TYPE_AIR, aqi) == 0) {
        const char *level = aqi < 50  ? "Good"       :
                            aqi < 100 ? "Moderate"   :
                                        "Sensitive";
        printf("[AirSensor] AQI %d (%s)\n", aqi, level);
      }
      sleep(10);
    }
    printf("[AirSensor] Done.\n");
    exit(0);
  }

  // Parent waits for all children to finish (~30 seconds)
  printf("[sensor_sim] All sensors running. Waiting for 30 readings each...\n");
  wait(0);
  wait(0);
  wait(0);

  printf("\n[sensor_sim] All sensor processes finished.\n");
  printf("Run 'sensor_read' to see the aggregated totals.\n");
  exit(0);
}
