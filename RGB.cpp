#include <iostream>
#include <fstream>
#include <cmath>
#include <string>
#include <vector>
using namespace std;

const double SAFE_DISTANCE = 100.0;
const double RISKY_DISTANCE = 50.0;
const string PALETTE_FILE = "safe_palette.txt";

class Color {
public:
    Color();
    Color(string name, int red, int green, int blue);

    string getName() const;
    int getRed() const;
    int getGreen() const;
    int getBlue() const;

private:
    string name_;
    int red_;
    int green_;
    int blue_;
};

bool readColor(int& r, int& g, int& b);
void colorDistance(int r1, int g1, int b1, int r2, int g2, int b2, double& distance);
int loadPalette(string fileName, vector<Color>& palette);
void sortDistance(vector<Color>& colors, int r1, int g1, int b1);
void collectSafeColors(const vector<Color>& palette, int r1, int g1, int b1, vector<Color>& safeColors);

int main() {
    vector<Color> palette;
    char again;

    int paletteCount = loadPalette(PALETTE_FILE, palette);
    cout << "Loaded " << paletteCount << " palette colors." << endl;

    do {
        int r1, g1, b1;
        int r2, g2, b2;
        bool validInput = false;

        while (!validInput) {
            cout << "Enter first color (R G B, 0-255): ";
            bool firstOk = readColor(r1, g1, b1);
            cout << "Enter second color (R G B, 0-255): ";
            bool secondOk = readColor(r2, g2, b2);

            if (firstOk && secondOk) {
                validInput = true;
            }
            else {
                cout << "Each value must be a number from 0 to 255, please try again!" << endl;
            }
        }

        double distance;
        colorDistance(r1, g1, b1, r2, g2, b2, distance);

        cout << "Euclidean RGB Distance: " << distance << endl;

        if (distance >= SAFE_DISTANCE) {
            cout << "Rating: Safe" << endl;
            cout << "SAFE: these colors should be easy to tell apart." << endl;
        }
        else {
            if (distance >= RISKY_DISTANCE) {
                cout << "Risky" << endl;
            }
            else {
                cout << "Too similar" << endl;
            }

            vector<Color> suggestions;
            collectSafeColors(palette, r1, g1, b1, suggestions);
            sortDistance(suggestions, r1, g1, b1);

            cout << "Safe replacements for the second color (best first):" << endl;

            int suggestionCount = suggestions.size();

            for (int i = 0; i < suggestionCount; i++) {
                double paletteDistance;
                colorDistance(r1, g1, b1, suggestions[i].getRed(), suggestions[i].getGreen(), suggestions[i].getBlue(), paletteDistance);

                cout << "  " << (i + 1) << ". " << suggestions[i].getName() << " (" << suggestions[i].getRed() << ", " << suggestions[i].getGreen() << ", " << suggestions[i].getBlue() << ") - distance " << paletteDistance << endl;
            }
            if (suggestionCount == 0) {
                cout << "  No palette color works with the first color. Try changing it." << endl;
            }
        }

        cout << "Check another pair? (y/n): ";
        cin >> again;
        cin.ignore(1000, '\n');
    } while (again == 'y' || again == 'Y');

    return 0;
}

Color::Color() {
    name_ = "Unnamed";
    red_ = 0;
    green_ = 0;
    blue_ = 0;
}

Color::Color(string name, int red, int green, int blue) {
    name_ = name;
    red_ = red;
    green_ = green;
    blue_ = blue;
}

string Color::getName() const {
    return name_;
}

int Color::getRed() const {
    return red_;
}

int Color::getGreen() const {
    return green_;
}

int Color::getBlue() const {
    return blue_;
}

bool readColor(int& r, int& g, int& b) {
    cin >> r >> g >> b;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }

    cin.ignore(1000, '\n');

    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        return false;
    }
    return true;
}

// Straight-line Euclidean distance Formula from https://en.wikipedia.org/wiki/Color_difference
void colorDistance(int r1, int g1, int b1, int r2, int g2, int b2, double& distance) {
    int dr = r2 - r1;
    int dg = g2 - g1;
    int db = b2 - b1;
    distance = sqrt(dr * dr + dg * dg + db * db);
}

// The vector is pass-by-reference
int loadPalette(string fileName, vector<Color>& palette) {
    ifstream inFile;
    string name;
    int r, g, b;

    inFile.open(fileName);

    if (inFile.fail()) {
        cout << "Could not open " << fileName << ", so no colors can be suggested." << endl;
        return 0;
    }

    while (inFile >> name >> r >> g >> b) {
        Color paletteColor(name, r, g, b);
        palette.push_back(paletteColor);
    }

    inFile.close();
    return palette.size();
}

void collectSafeColors(const vector<Color>& palette, int r1, int g1, int b1, vector<Color>& safeColors) {
    int paletteCount = palette.size();

    for (int i = 0; i < paletteCount; i++) {
        double paletteDistance;
        colorDistance(r1, g1, b1, palette[i].getRed(), palette[i].getGreen(), palette[i].getBlue(), paletteDistance);

        if (paletteDistance >= SAFE_DISTANCE) {
            safeColors.push_back(palette[i]);
        }
    }
}

// colors is pass-by-reference
// baseColor is pass-by-value
void sortDistance(vector<Color>& colors, int r1, int g1, int b1) {
    int colorCount = colors.size();

    for (int i = 0; i < colorCount - 1; i++) {
        int farthest = i;

        for (int j = i + 1; j < colorCount; j++) {
            double distanceJ;
            double distanceFarthest;
            colorDistance(r1, g1, b1, colors[j].getRed(), colors[j].getGreen(), colors[j].getBlue(), distanceJ);
            colorDistance(r1, g1, b1, colors[farthest].getRed(), colors[farthest].getGreen(), colors[farthest].getBlue(), distanceFarthest);

            if (distanceJ > distanceFarthest) {
                farthest = j;
            }
        }

        Color temp = colors[i];
        colors[i] = colors[farthest];
        colors[farthest] = temp;
    }
}