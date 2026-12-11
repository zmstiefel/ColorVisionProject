#include "Color.h"
#include <cmath>
#include <sstream>
#include <iomanip>

// Converts an RGB channel to linear RGB.
double toLinear(int channel) {
    double value = channel / 255.0;

    if (value <= 0.04045) {
        return value / 12.92;
    }
    else {
        return pow((value + 0.055) / 1.055, 2.4);
    }
}

// Converts linear RGB back to an integer from 0 to 255.
int toRGB(double value) {
    if (value < 0) {
        value = 0;
    }
    else if (value > 1) {
        value = 1;
    }

    if (value <= 0.0031308) {
        value = value * 12.92;
    }
    else {
        value = 1.055 * pow(value, 1.0 / 2.4) - 0.055;
    }

    return static_cast<int>(round(value * 255));
}

Color::Color() { //Default constructor! Makes default color black
    hexCode = "#000000";
    red = 0;
    green = 0;
    blue = 0;
}

Color::Color(string hex) { //Parameterized constructor, converts hex code into three seperate int values
    hexCode = hex;

    red = stoi(hex.substr(1, 2), nullptr, 16);
    green = stoi(hex.substr(3, 2), nullptr, 16);
    blue = stoi(hex.substr(5, 2), nullptr, 16);
}

// Parameterized constructor that converts RGB values into a hex code.
Color::Color(int r, int g, int b) {
    red = r;
    green = g;
    blue = b;

    stringstream converter;

    converter << "#" << uppercase << hex << setfill('0')
              << setw(2) << red
              << setw(2) << green
              << setw(2) << blue;

    hexCode = converter.str();
}

//allow us to recieve private member variables without directly accessing them
// getters
string Color::getHexCode() const { 
    return hexCode;
}

int Color::getRed() const {
    return red;
}

int Color::getGreen() const {
    return green;
}

int Color::getBlue() const {
    return blue;
}

double Color::getColorDifference(const Color& other) const {
    double redDifference = red - other.getRed();
    double greenDifference = green - other.getGreen();
    double blueDifference = blue - other.getBlue();

    return sqrt(
        redDifference * redDifference +
        greenDifference * greenDifference +
        blueDifference * blueDifference
    );
}

// Simulates color vision deficiency using transformation coefficients
// based on Machado, Oliveira, and Fernandes (2009).
Color Color::simulateColorblindness(int type) const {
    double r = toLinear(red);
    double g = toLinear(green);
    double b = toLinear(blue);

    double newRed = r;
    double newGreen = g;
    double newBlue = b;

    switch (type) {
        // Deuteranomaly and deuteranopia.
        case 1:
        case 2:
            newRed = 0.367322 * r + 0.860646 * g - 0.227968 * b;
            newGreen = 0.280085 * r + 0.672501 * g + 0.047413 * b;
            newBlue = -0.011820 * r + 0.042940 * g + 0.968881 * b;
            break;

        // Protanomaly and protanopia.
        case 3:
        case 4:
            newRed = 0.152286 * r + 1.052583 * g - 0.204868 * b;
            newGreen = 0.114503 * r + 0.786281 * g + 0.099216 * b;
            newBlue = -0.003882 * r - 0.048116 * g + 1.051998 * b;
            break;

        // Tritanomaly and tritanopia.
        case 5:
        case 6:
            newRed = 1.255528 * r - 0.076749 * g - 0.178779 * b;
            newGreen = -0.078411 * r + 0.930809 * g + 0.147602 * b;
            newBlue = 0.004733 * r + 0.691367 * g + 0.303900 * b;
            break;

        // Achromatopsia: grayscale approximation.
        case 7: {
            double gray = 0.2126 * r + 0.7152 * g + 0.0722 * b;

            newRed = gray;
            newGreen = gray;
            newBlue = gray;
            break;
        }
    }

    // Approximate partial color vision deficiencies.
    if (type == 1 || type == 3 || type == 5) {
        newRed = (r + newRed) / 2.0;
        newGreen = (g + newGreen) / 2.0;
        newBlue = (b + newBlue) / 2.0;
    }

    return Color(toRGB(newRed),
                 toRGB(newGreen),
                 toRGB(newBlue));
}

// Calculates the relative loss of RGB color difference.
double Color::getPercentageLoss(const Color& other, int type) const {
    double originalDifference = getColorDifference(other);

    // Prevent division by zero when colors are identical.
    if (originalDifference == 0) {
        return 0.0;
    }

    Color simulatedFirst = simulateColorblindness(type);
    Color simulatedSecond = other.simulateColorblindness(type);

    double simulatedDifference =
        simulatedFirst.getColorDifference(simulatedSecond);

    return ((originalDifference - simulatedDifference)
            / originalDifference) * 100.0;
}

