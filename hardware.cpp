#include "MeMCore.h"
#include "movement.h"

// This file includes the low level sensors built in with the MBot.

// Line sensor connected to Port 2
MeLineFollower lineSensor(PORT_2);

// === Motor objects ===
MeDCMotor leftMotor(M1);
MeDCMotor rightMotor(M2);
MeBuzzer buzzer;
MeUltrasonicSensor ultrasonic(PORT_1);

void setMotorSpeeds(int leftSpeed, int rightSpeed) {
    leftMotor.run(leftSpeed);
    rightMotor.run(rightSpeed);
}

void stopMotors() {
    leftMotor.stop();
    rightMotor.stop();
}

// === Ultrasonic sensor ===
#define MIN_WALL_DISTANCE_CM 8
#define ULTRASONIC_TIMEOUT_US 5000

double getUltrasonicDistance() {
    return ultrasonic.distanceCm(ULTRASONIC_TIMEOUT_US);
}

bool isLeftWallTooClose() {
    double distance = getUltrasonicDistance();
    // Ignore zero / invalid echo readings
    return distance > 0 &&
           distance < MIN_WALL_DISTANCE_CM;
}

// === Line sensor === 
int readLineSensorRaw() {
    return lineSensor.readSensors();
}

void initializeLineSensor() {
    
}
// === Black line detection ===

bool isBlackLine() {
    int reading = readLineSensorRaw();

    // Makeblock state 3 means both sensors
    // are OUT (neither detects black).
    // Stop if either sensor detects black
    return reading != 3;
}

 // =====================================
 // CELEBRATION MUSIC: GGEZ
 // =====================================
 const int BPM = 130;
 const int BEAT = 60000 / BPM;

 const int B5  = 988;
 const int B4  = 494;
 const int CS5 = 554;
 const int DS5 = 622;

 void playNote(int frequency, int duration) {
     int gap = 12;

     buzzer.tone(frequency, duration - gap);
     buzzer.noTone();
     delay(gap);
 }

 void celebrate() {

     // First phrase
     playNote(B5, BEAT / 2);
     playNote(B5, BEAT / 2);

     playNote(B4, BEAT / 2);
     playNote(B4, BEAT / 2);

     playNote(CS5, BEAT * 3 / 4);
     playNote(DS5, BEAT / 4);
     playNote(CS5, BEAT / 4);
     playNote(B4, BEAT / 4);

     // Rest
     delay(BEAT / 2);
     delay(BEAT * 4);

     // Second phrase
     delay(BEAT);

     playNote(B4, BEAT / 2);
     playNote(B4, BEAT / 2);

     playNote(CS5, BEAT / 2);
     playNote(DS5, BEAT / 4);
     playNote(CS5, BEAT / 4);
     playNote(B4, BEAT);

     buzzer.noTone();
 }
