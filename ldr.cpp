
#include <Arduino.h>
#include "LDR.h"
#include "Decoder.h"

// =====================================
// PIN DEFINITIONS
// =====================================

#define LDR_PIN A1

// Actual decoder mapping
#define BLUE_LED 0
#define RED_LED 1
#define GREEN_LED 2

// Time for LDR to settle for consistency!
#define LED_SETTLE_MS 100

// Maximum allowed squared distance
#define MAX_COLOUR_DISTANCE_SQ 10000L

// =====================================
// CALIBRATION REFERENCES
// =====================================

// Order of light up is BRG
struct ColourReference {
    Colour colour;
    int blue;
    int red;
    int green;
};

//Array of colour values
const ColourReference references[] = {
    // Colour       Blue  Red  Green
    {RED,           519,  626, 744},
    {ORANGE,        521,  629, 764},
    {PINK,          613,  634, 792},
    {WHITE,         642,  635, 817},
    {GREEN,         564,  579, 789},
    {LIGHT_BLUE,    623,  572, 789}
};


#define NUM_COLOURS 6

// =====================================
// INITIALIZATION
// =====================================

void initializeLDR() {
    pinMode(LDR_PIN, INPUT);
}

// =====================================
// READ ONE LED
// =====================================

int readLED(int output) {

    selectDecoder(output);

    delay(LED_SETTLE_MS); //Prevent readings from being affetced by previous

    // Discard first ADC reading
    analogRead(LDR_PIN);

    long total = 0;

    for (int i = 0; i < 10; i++) {
        total += analogRead(LDR_PIN);
        delay(2);
    }

    return total / 10; //Take the average reading.
}

// === Read RGB ===
RGBReading readRGB() {
    RGBReading reading;

    reading.blue = readLED(BLUE_LED);
    reading.red = readLED(RED_LED);
    reading.green = readLED(GREEN_LED);

    return reading; 
}

// =====================================
// CLASSIFY COLOUR
// =====================================

//We use a Pythagorean sum approach to find the distance.
//Closest distance to a colour matches it.
Colour classifyRGB(RGBReading reading) {

    long bestDistance = 2147483647L; //int max
    Colour bestColour = UNKNOWN;

    for (int i = 0; i < NUM_COLOURS; i++) {

        long db = (long)reading.blue -
                  references[i].blue;

        long dr = (long)reading.red -
                  references[i].red;

        long dg = (long)reading.green -
                  references[i].green;

        long distance =
            db * db +
            dr * dr +
            dg * dg;

        if (distance < bestDistance) {
            bestDistance = distance;
            bestColour = references[i].colour;
        } //Assign the colour with closest average value.
    }

    // Reject readings too far from references
    if (bestDistance > MAX_COLOUR_DISTANCE_SQ) {
        return UNKNOWN;
    }

    return bestColour;
}

// =====================================
// DETECT COLOUR
// =====================================

Colour detectColour() {

    // First cycle to filter the first reading, let sensor settle
    readRGB();

    delay(50);

    // Actual measurement
    RGBReading reading = readRGB();

    return classifyRGB(reading);
}

// =====================================
// calibration code
// =====================================

/*void calibrateLDR() {

    RGBReading reading = readRGB();

    Serial.print("BLUE: ");
    Serial.print(reading.blue);

    Serial.print(" | RED: ");
    Serial.print(reading.red);

    Serial.print(" | GREEN: ");
    Serial.println(reading.green);
}*/
