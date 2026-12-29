
#ifndef MOVEMENT_H
#define MOVEMENT_H

void goForward(int forwardTime);
void stopMotors();

void turnLeft();
void turnRight();

void leftUTurn();
void rightUTurn();
void doubleLeftTurn();
void doubleRightTurn();

// Continuous movement for wall following
void moveForwardContinuous();
void nudgeRight();
void nudgeLeft();
// Celebration music
void celebrate();
#endif
