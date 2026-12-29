
#include <Arduino.h>
#include "Decoder.h"

// Decoder connected to Port 3
#define DECODER_A A2
#define DECODER_B A3

void initializeDecoder() {
    pinMode(DECODER_A, OUTPUT);
    pinMode(DECODER_B, OUTPUT);

    // Initially select Y0 (Blue LED)
    selectDecoder(0);
}

void selectDecoder(int output) {
    digitalWrite(DECODER_A,
                 (output & 1) ? HIGH : LOW);

    digitalWrite(DECODER_B,
                 (output & 2) ? HIGH : LOW);
    // Convert output (0-3) into two binary select signals
}
