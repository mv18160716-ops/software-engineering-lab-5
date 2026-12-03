#include <iostream>
#include <fstream>
#include <cmath>
#include <filesystem>
#include <sstream>
#include <string>
using namespace std;

void checkValidInput(bool valid) {
    if (!valid) {
        throw "Incorrect input";
    }
}

void checkValidParams(double a, double b, double h, int n) {
    if (n < 1) {
        throw "n must be greater than 0";
    }

    if (a > b) {
        throw "Invalid interval";
    }

    if (h <= 0) {
        throw "Step must be greater than 0";
    }
}

int readInteger(string text) {
    istringstream input(text);
    int value;
    char extra;

    checkValidInput(bool(input >> value) && !(input >> extra));

    return value;
}

double calculate(double x, int n) {
    if (n < 1) {
        throw "n must be greater than 0";
    }

    double y;

    if (x <= 0) {
        y = 0;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                double d = x - i + j;

                if (abs(d) < 1e-10) {
                    throw "Division by zero";
                }

                y = y + 1.0 / d;
            }
        }
    }
    else {
        y = 1;

        for (int i = 1; i <= n; i++) {
            y = y * (1.0 / x - 1.0 / i);
        }
    }

    return y;
}

#ifndef UNIT_TEST

int main() {
    int repeat = 1;

    while (repeat == 1) {
        try {
            double a, b, h;
            int n, choice;
            string text;

            cout << "Enter a: ";
            cin >> a;
            checkValidInput(!cin.fail());

            cout << "Enter b: ";
            cin >> b;
            checkValidInput(!cin.fail());

            cout << "Enter h: ";
            cin >> h;
            checkValidInput(!cin.fail());

            cout << "Enter n: ";
            cin >> text;
            checkValidInput(!cin.fail());

            n = readInteger(text);

            checkValidParams(a, b, h, n);

            cout << "Save (0 - No, 1 - TXT, 2 - CSV): ";
            cin >> text;
            checkValidInput(!cin.fail());

            choice = readInteger(text);
            checkValidInput(choice >= 0 && choice <= 2);

            ofstream file;
            string filename;

            if (choice == 1) {
                filename = "calculation_result.txt";
            }

            if (choice == 2) {
                filename = "calculation_result.csv";
            }

            if (choice != 0) {
                file.open(filename);

                if (!file) {
                    throw "Cannot open file";
                }

                if (choice == 2) {
                    file << "x,y\n";
                }
            }

            int success = 0;
            int failed = 0;

            for (int k = 0; a + k * h <= b + 1e-10; k++) {
                double x = a + k * h;

                if (abs(x) < 1e-10) {
                    x = 0;
                }

                string result;

                try {
                    double y = calculate(x, n);

                    if (y == 0) {
                        y = 0;
                    }

                    ostringstream out;
                    out << y;

                    result = out.str();
                    success++;
                }
                catch (const char* error) {
                    result = "Undefined";
                    failed++;
                }

                cout << "x = " << x
                    << "; y = " << result << endl;

                if (choice == 1) {
                    file << "x = " << x
                        << "; y = " << result << endl;
                }

                if (choice == 2) {
                    file << x << "," << result << endl;
                }
            }

            if (choice != 0) {
                file.close();

                cout << "File path: "
                    << filesystem::absolute(filename).string()
                    << endl;
            }

            cout << "Successful: " << success << endl;
            cout << "Undefined: " << failed << endl;

            cout << "Repeat? (1 - Yes, 0 - No): ";
            cin >> text;
            checkValidInput(!cin.fail());

            repeat = readInteger(text);
            checkValidInput(repeat == 0 || repeat == 1);
        }
        catch (const char* error) {
            cout << error << endl;
            return 1;
        }
    }

    return 0;
}

#endif