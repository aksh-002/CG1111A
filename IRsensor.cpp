
#include <Arduino.h>
#include "IRSensor.h"
#include "Decoder.h"

// =====================================
// PIN DEFINITIONS
// =====================================
#define IR_DETECTOR A0

#define IR_OFF_OUTPUT 0
#define IR_ON_OUTPUT 3

// Settling time
#define IR_SETTLE_MS 10

// Number of readings to average
#define IR_SAMPLES 10

// Wall distance threshold
#define IR_CLOSE_THRESHOLD 100

// =====================================
// INITIALIZATION
// =====================================
void initializeIRSensor() {
    pinMode(IR_DETECTOR, INPUT);

    // Start with IR emitter OFF
    selectDecoder(IR_OFF_OUTPUT);
}

// =====================================
// READ AVERAGE IR VALUE
// =====================================
int readAverageIR(int decoderOutput) {

    selectDecoder(decoderOutput);

    delay(IR_SETTLE_MS);

    long total = 0;

    for (int i = 0; i < IR_SAMPLES; i++) {
        total += analogRead(IR_DETECTOR);
        delay(2);
    }

    return total / IR_SAMPLES;
}

// =====================================
// GET IR DIFFERENCE - use difference method to minimize ambient interference
// =====================================

int getIRDifference() {

    // IR emitter OFF
    int irOff = readAverageIR(IR_OFF_OUTPUT);

    // IR emitter ON
    int irOn = readAverageIR(IR_ON_OUTPUT);

    // Turn IR emitter OFF again
    selectDecoder(IR_OFF_OUTPUT);

    return irOff - irOn;
}

// =====================================
// WALL DETECTION
// =====================================
bool isRightWallTooClose() {

    int difference = getIRDifference();
    return difference > IR_CLOSE_THRESHOLD;
}

/*void calibrateIRSensor() {

    // IR emitter OFF
    int irOff = readAverageIR(IR_OFF_OUTPUT);

    // IR emitter ON
    int irOn = readAverageIR(IR_ON_OUTPUT);

    // Turn emitter OFF
    selectDecoder(IR_OFF_OUTPUT);

    int difference = irOff - irOn;

    float voltageOff = irOff * 5.0 / 1023.0;
    float voltageOn = irOn * 5.0 / 1023.0;

    Serial.println("================================");

    Serial.print("IR OFF: ");
    Serial.print(irOff);
    Serial.print(" (");
    Serial.print(voltageOff, 3);
    Serial.println(" V)");

    Serial.print("IR ON : ");
    Serial.print(irOn);
    Serial.print(" (");
    Serial.print(voltageOn, 3);
    Serial.println(" V)");

    Serial.print("DIFFERENCE: ");
    Serial.print(difference);
    Serial.print(" ADC | ");
    Serial.print(voltageOff - voltageOn, 3);
    Serial.println(" V");

    Serial.println("================================");
}
*/