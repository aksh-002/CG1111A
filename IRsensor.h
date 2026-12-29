
#ifndef IR_SENSOR_H
#define IR_SENSOR_H

// Initialize sensor
void initializeIRSensor();

// Return IR OFF - IR ON difference
int getIRDifference();

// Print calibration readings
void calibrateIRSensor();

// Check whether right wall is too close
bool isRightWallTooClose();

#endif
