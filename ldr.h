
#ifndef LDR_H
#define LDR_H

// =====================================
// RGB READING
// =====================================

struct RGBReading {
    int red;
    int green;
    int blue;
};

// using enum helps to make code more readable
// can use the name of color instead of an integer.
enum Colour {
    RED,
    ORANGE,
    PINK,
    WHITE,
    GREEN,
    LIGHT_BLUE,
    UNKNOWN
};

// === LDR related functions. ===
Colour classifyRGB(RGBReading reading);
void initializeLDR();

RGBReading readRGB();

Colour detectColour();

void calibrateLDR();

#endif
