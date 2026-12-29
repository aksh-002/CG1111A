
#include <Arduino.h>
#include "hardware.h"
#include "movement.h"

// =====================================
// CALIBRATED TURNING TIMES
// =====================================

#define LEFT_TURN_TIME_MS_90 700
#define RIGHT_TURN_TIME_MS_90 700

#define LEFT_TURN_TIME_MS_180 1300
#define RIGHT_TURN_TIME_MS_180 1300

#define DOUBLE_TURN_FORWARD_MS 1150

// =====================================
// CALIBRATED MOTOR SPEEDS
// =====================================

int leftForwardSpeed = 230;
int rightForwardSpeed = 200;

int leftTurnSpeed = 150;
int rightTurnSpeed = 150;

int leftUTurnSpeed = 150;
int rightUTurnSpeed = 150;

// =====================================
// FORWARD MOVEMENT
// =====================================

void goForward(int forwardTime) {
    setMotorSpeeds(
        leftForwardSpeed,
        -rightForwardSpeed
    );

    delay(forwardTime);
    stopMotors();
}

void moveForwardContinuous() {
    setMotorSpeeds(
        leftForwardSpeed,
        -rightForwardSpeed
    );
}

// =====================================
// WALL AVOIDANCE
// =====================================

#define NUDGE_REDUCTION 50

void nudgeRight() {
    setMotorSpeeds(
        leftForwardSpeed - NUDGE_REDUCTION,
        -rightForwardSpeed
    );
}

void nudgeLeft() {
    setMotorSpeeds(
        leftForwardSpeed,
        -(rightForwardSpeed - NUDGE_REDUCTION)
    );
}

// =====================================
// 90-DEGREE TURNS
// =====================================

void turnLeft() {
    setMotorSpeeds(leftTurnSpeed, rightTurnSpeed);
    delay(LEFT_TURN_TIME_MS_90);
    stopMotors();
}

void turnRight() {
    setMotorSpeeds(-leftTurnSpeed, -rightTurnSpeed);
    delay(RIGHT_TURN_TIME_MS_90);
    stopMotors();
}

// =====================================
// 180-DEGREE TURNS
// =====================================

void leftUTurn() {
    setMotorSpeeds(leftUTurnSpeed, rightUTurnSpeed);
    delay(LEFT_TURN_TIME_MS_180);
    stopMotors();
}

void rightUTurn() {
    setMotorSpeeds(-leftUTurnSpeed, -rightUTurnSpeed);
    delay(RIGHT_TURN_TIME_MS_180);
    stopMotors();
}

// =====================================
// DOUBLE TURNS
// =====================================

void doubleLeftTurn() {
    turnLeft();
    delay(300);

    goForward(DOUBLE_TURN_FORWARD_MS);
    delay(300);

    turnLeft();
}

void doubleRightTurn() {
    turnRight();
    delay(300);

    goForward(DOUBLE_TURN_FORWARD_MS);
    delay(300);

    turnRight();
}
