#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip> // Found in cplusplus.com.
#include <cctype>  // Found in cplusplus.com.
#include <cmath>
#include <limits>  // Found in cplusplus.com.
#include "Color.h"

using namespace std;

// Function prototypes: tell main() which functions are available.
bool isValidHex(string hexCode);
void getColors(vector<string>& colors, int count);
double getLuminance(string hexCode);
double getContrastRatio(string firstColor, string secondColor);
void displayResults(const vector<string>& colors, ostream& output);
void saveResults(const vector<string>& colors);
void displayColorblindTypes();

// Version 3.0: displays colorblindness comparison results.
void displayColorblindResults(const vector<Color>& colorObjects,
                              ostream& output);

int main() {
    char testAgain = 'y';

    //while loop: keeps running while user types 'y' or 'Y'.

    //Intro (work in progress).
    cout << "Welcome to the Color Compatibility Checker 3.0!\n";
    cout << "Compare hex colors for text/background contrast.\n";
    cout << "Note: Contrast does not guarantee colorblind accessibility.\n";
    cout << "Explore how color differences change under seven types of colorblindness.\n";

    while (testAgain == 'y' || testAgain == 'Y') {

        //variables: store the number of colors and menu choice.
        int colorCount = 0;

        // New: user chooses how many colors to enter.
        cout << "\nHow many colors would you like to test (2-20)? ";

        while (true) {
            if (!(cin >> colorCount)) {

                // Prevent infinite loops when input ends.
                if (cin.eof() || cin.bad()) {
                    return 0;
                }

                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            else if (colorCount >= 2 && colorCount <= 20) {
                break;
            }

            cout << "Please enter a whole number from 2 to 20: ";
        }

        // Vector stores as many hex colors as the user selects.
        vector<string> colors;
        getColors(colors, colorCount);

        // Prevent further input when the input stream has ended.
        if (cin.eof() || cin.bad()) {
            return 0;
        }

        // Version 3.0: store entered colors as Color objects.
        vector<Color> colorObjects;

        for (int i = 0; i < static_cast<int>(colors.size()); i++) {
            Color newColor(colors[i]);
            colorObjects.push_back(newColor);
        }

        if (colorObjects.size() >= 2) {
            cout << "Original RGB difference: "
                 << colorObjects[0].getColorDifference(colorObjects[1])
                 << endl;
        }

        // allow the user to quit early without losing entered colors.
        if (colors.size() < 2) {
            cout << "At least two colors are needed for comparison.\n";
        }
        else {

            //standard I/O input color names (now hex codes).
            int option = 0;

            while (option != 4) {
                cout << "\n1. Compare all color pairs\n";
                cout << "2. Check for duplicate colors\n";
                cout << "3. Save results to a file\n";
                cout << "4. Finish this set\n";
                cout << "5. Check colorblind compatibility\n";
                cout << "6. Learn about types of colorblindness\n";
                cout << "Enter choice (1-6): ";

                if (!(cin >> option)) {

                    // Prevent an infinite loop when input ends.
                    if (cin.eof() || cin.bad()) {
                        return 0;
                    }

                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    option = 0;
                }

                //decision 1 switch statement.
                switch (option) {

                    case 1:
                        displayResults(colors, cout);
                        break;

                    case 2: {
                        //decisions 2 and 3 if else if and else.
                        // New: nested loops check each unique pair for duplicates.
                        bool foundDuplicate = false;

                        for (int i = 0; i < static_cast<int>(colors.size()); i++) {
                            for (int j = i + 1; j < static_cast<int>(colors.size()); j++) {

                                if (colors[i] == colors[j]) {
                                    cout << "Duplicate: color " << i + 1
                                         << " and color " << j + 1
                                         << " (" << colors[i] << ")\n";

                                    foundDuplicate = true;
                                }
                            }
                        }

                        if (!foundDuplicate) {
                            cout << "No duplicate colors found.\n";
                        }

                        break;
                    }

                    case 3:
                        saveResults(colors);
                        break;

                    case 4:
                        break;

                    case 5:
                        displayColorblindResults(colorObjects, cout);
                        break;

                    case 6:
                        displayColorblindTypes();
                        break;

                    default:
                        cout << "Invalid choice! Please enter 1, 2, 3, 4, 5 or 6.\n";
                        break;
                }
            }
        }

        //do while for invalid input (implemented here with while).
        cout << "\nWould you like to test another set? (y/n): ";
        cin >> testAgain;

        // Prevent an infinite loop when input ends.
        if (!cin) {
            return 0;
        }

        while (testAgain != 'y' && testAgain != 'Y' &&
               testAgain != 'n' && testAgain != 'N') {

            cout << "Please enter y or n: ";
            cin >> testAgain;

            if (!cin) {
                return 0;
            }
        }

        cout << "\n";
    }

    //at the end, always prints Done!
    cout << "Done!\n";

    return 0;
}

// New function: pass-by-value receives a copy of the hex code.
// Returns true only when the code is # followed by six hex digits.
bool isValidHex(string hexCode) {
    if (hexCode.length() != 7 || hexCode[0] != '#') {
        return false;
    }

    for (int i = 1; i < 7; i++) {
        if (!isxdigit(static_cast<unsigned char>(hexCode[i]))) {
            return false;
        }
    }

    return true;
}

// New function: pass-by-reference adds entries to the original vector.
// A loop asks for each color and repeats the prompt for invalid input.
// New: the user can enter Q or q to stop entering colors early.
void getColors(vector<string>& colors, int count) {
    for (int i = 0; i < count; i++) {
        string hexCode;

        do {
            cout << "Enter hex code for color " << i + 1
                 << " (example #FF0000, or Q to quit): ";
            cin >> hexCode;

            // Prevent an infinite loop when input ends.
            if (!cin) {
                return;
            }

            // New: quit color entry without losing previous colors.
            if (hexCode == "Q" || hexCode == "q") {
                cout << "Color entry finished. "
                     << colors.size() << " colors saved.\n";
                return;
            }

            if (!isValidHex(hexCode)) {
                cout << "Invalid hex code! Use # followed by six hex digits.\n";
            }

        } while (!isValidHex(hexCode));

        // New: convert lowercase hex letters to uppercase.
        for (char& letter : hexCode) {
            letter = static_cast<char>(
                toupper(static_cast<unsigned char>(letter))
            );
        }

        colors.push_back(hexCode);
    }
}

// New function: convert each hex color channel to a number.
// Calculate WCAG relative luminance from a six-digit sRGB hex code.
double getLuminance(string hexCode) {
    double channels[3];

    for (int i = 0; i < 3; i++) {
        int channel = stoi(hexCode.substr(1 + i * 2, 2), nullptr, 16);
        double value = channel / 255.0;

        channels[i] = (value <= 0.04045)
                      ? value / 12.92
                      : pow((value + 0.055) / 1.055, 2.4);
    }

    return 0.2126 * channels[0]
         + 0.7152 * channels[1]
         + 0.0722 * channels[2];
}

// New function: calculate contrast between two colors.
// The lighter color is divided by the darker color using the WCAG formula.
double getContrastRatio(string firstColor, string secondColor) {
    double first = getLuminance(firstColor);
    double second = getLuminance(secondColor);

    double lighter = (first > second) ? first : second;
    double darker = (first > second) ? second : first;

    return (lighter + 0.05) / (darker + 0.05);
}

// New function: nested loops compare every unique pair of colors.
// ostream lets the same report go to the console or an output file.
void displayResults(const vector<string>& colors, ostream& output) {
    output << "\nColor contrast results:\n";
    output << fixed << setprecision(2);

    for (int i = 0; i < static_cast<int>(colors.size()); i++) {
        for (int j = i + 1; j < static_cast<int>(colors.size()); j++) {

            double ratio = getContrastRatio(colors[i], colors[j]);

            output << colors[i] << " and " << colors[j]
                   << ": " << ratio << ":1 - ";

            if (ratio >= 4.5) {
                output << "Passes WCAG AA for normal-sized text";
            }
            else if (ratio >= 3.0) {
                output << "Passes WCAG AA for large text only";
            }
            else {
                output << "Does not meet WCAG AA text contrast minimums";
            }

            if (colors[i] == colors[j]) {
                output << " (duplicate colors)";
            }

            output << "\n";
        }
    }

    output << "Contrast measures readability, not colorblind distinguishability.\n";
}

// New function: file output saves the colors and comparison results.
// ofstream creates or replaces the report file.
void saveResults(const vector<string>& colors) {
    ofstream outputFile("color_results.txt");

    if (!outputFile.is_open()) {
        cout << "Error: Could not open color_results.txt for writing.\n";
        return;
    }

    outputFile << "Color Compatibility Checker 3.0\n";
    outputFile << "Entered colors:\n";

    for (int i = 0; i < static_cast<int>(colors.size()); i++) {
        outputFile << i + 1 << ". " << colors[i] << "\n";
    }

    displayResults(colors, outputFile);

    // Version 3.0: create Color objects for the saved report.
    vector<Color> colorObjects;

    for (int i = 0; i < static_cast<int>(colors.size()); i++) {
        Color newColor(colors[i]);
        colorObjects.push_back(newColor);
    }

    // Save colorblindness results alongside contrast results.
    displayColorblindResults(colorObjects, outputFile);

    outputFile.close();

    cout << "Results saved to color_results.txt\n";
    cout << "Note: Saving again will replace the previous report.\n";
}

// Version 3.0: compares each color pair under seven
// different types of color vision deficiency.
void displayColorblindResults(const vector<Color>& colorObjects,
                              ostream& output) {

    string types[7] = {
        "Deuteranomaly (approximation)",
        "Deuteranopia",
        "Protanomaly (approximation)",
        "Protanopia",
        "Tritanomaly (approximation)",
        "Tritanopia (approximation)",
        "Achromatopsia (grayscale approximation)"
    };

    output << "\nColorblindness compatibility results:\n";
    output << "Relative loss of RGB color difference:\n";
    output << fixed << setprecision(2);

    for (int i = 0; i < static_cast<int>(colorObjects.size()); i++) {
        for (int j = i + 1;
             j < static_cast<int>(colorObjects.size()); j++) {

            output << "\n" << colorObjects[i].getHexCode()
                   << " and " << colorObjects[j].getHexCode()
                   << ":\n";

            double originalDifference =
                colorObjects[i].getColorDifference(colorObjects[j]);

            output << "Original RGB difference: "
                   << originalDifference << "\n";

            // Prevent percentage calculations for identical colors.
            if (originalDifference == 0) {
                output << "Identical colors. Percentage loss "
                       << "cannot be calculated.\n";
            }
            else {
                // Test all seven types of color vision deficiency.
                for (int type = 1; type <= 7; type++) {

                    double loss = colorObjects[i].getPercentageLoss(
                        colorObjects[j], type);

                    output << types[type - 1] << ": ";

                    if (loss >= 0) {
                        output << loss << "% difference lost\n";
                    }
                    else {
                        output << -loss << "% difference gained\n";
                    }
                }
            }
        }
    }

    output << "\nThese percentages measure estimated RGB differences,\n";
    output << "not guaranteed colorblind accessibility.\n";
    output << "Consider using labels, symbols, or patterns.\n";
}

// Version 3.0: explains different types of color vision deficiency.
void displayColorblindTypes() {
    cout << "\nTypes of colorblindness:\n";
    cout << "Deuteranomaly: altered green perception.\n";
    cout << "Deuteranopia: absent green-sensitive cone function.\n";
    cout << "Protanomaly: altered red perception.\n";
    cout << "Protanopia: absent red-sensitive cone function.\n";
    cout << "Tritanomaly: altered blue perception.\n";
    cout << "Tritanopia: absent blue-sensitive cone function.\n";
    cout << "Achromatopsia: little or no color perception.\n";

    cout << "\nHigher percentage loss means the simulated colors\n";
    cout << "have become more similar in RGB values.\n";
    cout << "Results are estimates, not accessibility guarantees.\n";
}