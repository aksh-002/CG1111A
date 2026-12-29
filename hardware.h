
#ifndef HARDWARE_H
#define HARDWARE_H

// function declarations for hardware cpp

// =====================================
// MOTOR CONTROL
// =====================================

void setMotorSpeeds(int leftSpeed, int rightSpeed);
void stopMotors();

// =====================================
// ULTRASONIC SENSOR
// =====================================

double getUltrasonicDistance();
bool isLeftWallTooClose();

// =====================================
// LINE SENSOR
// =====================================

bool isBlackLine();
void calibrateLineSensor();

// =====================================
// BUZZER
// =====================================

void playNote(int frequency, int duration);
void celebrate();

#endif
