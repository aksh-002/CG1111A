
#include "hardware.h"
#include "movement.h"
#include "IRSensor.h"
#include "Decoder.h"
#include "LDR.h"

// =====================================
// U-TURN WALL THRESHOLDS - only used when hit orange
// =====================================
#define UTURN_LEFT_CLOSE_CM 10.5
#define UTURN_RIGHT_CLOSE_IR 100

// =====================================
// WALL DETECTION THRESHOLDS - for regular traversal
// =====================================
#define IR_THRESHOLD 100
#define ULTRASONIC_THRESHOLD_CM 7.0

// Time to move forward after a turn
// to clear the black strip
#define CLEAR_LINE_FORWARD_MS 400

// Delay after stopping before colour reading for consistency
#define COLOUR_SETTLE_MS 100

void setup() {

    initializeDecoder();
    initializeIRSensor();

    initializeLDR();

    delay(1000);
}


void loop() {

    //check black line.

    if (isBlackLine()) {

        stopMotors();
        delay(COLOUR_SETTLE_MS); //to stabilize readings

        // Discard first RGB cycle to avoid inconsistencies.
        readRGB();
        delay(100);

        RGBReading reading = readRGB();
        // Classify using the SAME reading
        Colour detected = classifyRGB(reading);


        
    //Based on the color, give the corresponding movement.
        
    // RED: Turn left 90 degrees
        if (detected == RED) {
            turnLeft();
        }

    // GREEN: Turn right 90 degrees
        else if (detected == GREEN) {
            turnRight();
        }

// ORANGE: U-turn away from the closer wall
        else if (detected == ORANGE) {

        // Read both wall sensors
            double leftDistance = getUltrasonicDistance();
            int rightIR = getIRDifference();

    

        // Determine which walls are too close
            bool leftClose =
                leftDistance > 0 &&
                leftDistance < UTURN_LEFT_CLOSE_CM;

            bool rightClose =
                rightIR > UTURN_RIGHT_CLOSE_IR;

        // Choose U-turn direction
            if (leftClose && !rightClose) {
                //Left wall close, turn right.
                rightUTurn();
            }
            else if (rightClose && !leftClose) {
                //Right wall close, turn left.
                leftUTurn();
            }
            else if (!leftClose && !rightClose) {
                //Both walls OK, can just turn left.
                leftUTurn();
            }
            else {
                //Both sides close, U turn unsafe
                //Just in case sensors error
                stopMotors();

                while (true) {
                    delay(100);
                }
            }
        }

    // PINK: Two successive left turns
        else if (detected == PINK) {
            
            doubleLeftTurn();
        }

    // LIGHT BLUE: Two successive right turns
        else if (detected == LIGHT_BLUE) {
            
            doubleRightTurn();
        }

    // WHITE: Finish line reached. Stop and play song.
        else if (detected == WHITE) {
            
            stopMotors();
            celebrate();

        // Stop permanently
            while (true) {
                delay(100);
            }
        }

    // UNKNOWN: Stop for safety
        else {
            
            stopMotors();

            while (true) {
            delay(100);
            }
        }

     
        

    goForward(CLEAR_LINE_FORWARD_MS);

    delay(200);

    
    }

    //Black line cleared.

    //Wall avoidance code below: 

    double leftDistance = getUltrasonicDistance();
    int irDifference = getIRDifference();

    //Determine, using the sensor functions, whether too close to wall
    bool leftTooClose =
        leftDistance > 0 &&
        leftDistance < ULTRASONIC_THRESHOLD_CM;

    bool rightTooClose =
        irDifference > IR_THRESHOLD;

    if (leftTooClose) {
        nudgeRight();
    }
    else if (rightTooClose) {
        nudgeLeft();
    }
    else {
        moveForwardContinuous();
    }
    
}


    

