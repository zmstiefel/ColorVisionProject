// This file tells main.cpp what our class contains and what functions are available
#ifndef COLOR_H_
#define COLOR_H_

#include <string>

using namespace std;

class Color {
 private:
    string hexCode;
    int red;
    int green;
    int blue;

 public:
    Color();
    Color(string hex);
    Color(int r, int g, int b); //creates new color object using RGB values

    string getHexCode() const;
    int getRed() const;
    int getGreen() const;
    int getBlue() const;
  
    // Simulates a specific type of color vision deficiency.
    Color simulateColorblindness(int type) const;
    
    // Calculates the percentage of RGB difference lost.
    double getPercentageLoss(const Color& other, int type) const;
    
    // Calculates the RGB difference between two colors.
    double getColorDifference(const Color& other) const;
};

#endif