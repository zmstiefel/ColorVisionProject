**version 2.0**

Version 2.0 improves the Color Compatibility Checker by allowing users to enter custom hexadecimal color codes instead of selecting from eight predetermined colors. Users can now enter between 2 and 20 colors, and the program automatically compares every possible pair.

New Features

Hex Codes: Users enter colors using hex codes such as #FF0000. Invalid codes are rejected.

Multiple Colors: Users choose how many colors to enter. Typing Q allows them to stop early without losing previously entered colors.

Contrast Checking: The program calculates contrast ratios and evaluates whether combinations meet WCAG AA text contrast requirements.

Duplicate Detection: Checks whether the same color was entered multiple times.

Saving Results: Users can save their colors and comparison results to color_results.txt, which the program creates automatically.

New C++ Concepts

Vectors: A vector stores the user's hex codes.

Functions: Six functions handle input validation, collecting colors, calculating luminance and contrast, displaying results, and saving results.

Parameters: Pass-by-value is used to examine individual hex codes, while pass-by-reference allows functions to access or modify the original vector.

Return Types: Functions use bool, double, and void.

File I/O: ofstream writes the results to a text file.

Loops and Decisions: Loops collect and compare colors, while conditional statements validate input and evaluate results.

Improvements

Version 1.0 only warned users about red-green combinations. Version 2.0 replaces this limited check with numerical contrast calculations and improves input validation. However, contrast calculations do not directly determine whether colors are distinguishable to people with colorblindness.

## Getting Started

**version 3.0 Updates**

Version 3.0 improves the Color Compatibility Checker by expanding its functionality to address seven different types of colorblindness. All previous functionality from version 2.0 remains available.

New Features

Colorblindness Simulations: The program simulates deuteranomaly, deuteranopia, protanomaly, protanopia, tritanomaly, tritanopia, and achromatopsia.

Percentage Loss: The program calculates the RGB difference between two colors before and after simulating colorblindness. It then calculates the percentage of the original RGB difference that was lost. A higher percentage loss means the simulated colors have become more similar in RGB values.

Educational Information: Users can learn about the seven types of colorblindness by selecting option 6.

Saving Results: The saved color_results.txt file now includes both contrast and colorblindness comparison results.

New C++ Concepts

Classes: A Color class was created using separate Color.h and Color.cpp files. The class stores color information and performs colorblindness calculations.

Encapsulation and Information Hiding: Private member variables store the hex code and RGB values. Public member functions allow access to these values without directly modifying them.

Constructors: Three constructors allow Color objects to be created using default values, hex codes, or RGB values.

Getters: Getter functions return the private member variables.

Vectors: A vector of Color objects stores the colors entered by the user. The original vector of strings is still used for contrast checking.

Arrays: An array stores the names of the seven types of colorblindness.

Functions: New functions calculate RGB differences, simulate colorblindness, calculate percentage loss, and display results.

Parameters: Pass-by-value is used for hex codes, RGB values, and simulation types. Pass-by-reference is used when comparing Color objects and accessing vectors.

Return Types: Functions return different data types, including string, int, double, Color, and void.

Loops: Three nested loops compare every unique color pair under each type of colorblindness.

Decisions: A switch statement determines which colorblindness simulation to perform. Conditional statements determine whether RGB difference was lost or gained.

File I/O: The existing file output function has been expanded to save colorblindness results alongside contrast results.

How to Use

Enter between 2 and 20 hexadecimal color codes.

1. Compare all color pairs
2. Check for duplicate colors
3. Save results to a file
4. Finish this set
5. Check colorblind compatibility
6. Learn about types of colorblindness

Option 5 displays the percentage of RGB difference lost or gained under each type of colorblindness.

A loss of 0% means the original RGB difference remains unchanged. A loss of 50% means half of the original RGB difference was lost. A loss of 100% means the simulated colors have identical RGB values.

Improvements

Version 3.0 improves upon the previous deliverable by examining color differences rather than relying only on contrast. The program also prevents division by zero when comparing identical colors.

The colorblindness simulations use mathematical coefficients based on research by Machado, Oliveira, and Fernandes (2009). Partial colorblindness simulations use an approximation, while achromatopsia is approximated using grayscale.

The results are experimental estimates of RGB color difference and do not guarantee colorblind accessibility. Users should also consider using labels, symbols, and patterns instead of relying entirely on color.

Research Reference

Machado, Oliveira, and Fernandes (2009). A Physiologically-based Model for Simulation of Color Vision Deficiency.