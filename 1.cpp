

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <cmath> 
#include "json.hpp"

// Use the nlohmann namespace for JSON functionality.
using json = nlohmann::json;

// Use the standard namespace to avoid prefixing with std::
using namespace std;
\
struct Point {
    long long x;
    long double y;
};

/**
 * @brief 
 * MODIFICATION: 
 *
 * @param value 
 * @return 
 */
long double decodeYValue(const string& value, int base) {
    long double result = 0.0;
    long double power = 1.0;

    // Iterate through the string from right to left.
    for (int i = value.length() - 1; i >= 0; i--) {
        int digit;
        if (value[i] >= '0' && value[i] <= '9') {
            digit = value[i] - '0';
        } else if (value[i] >= 'a' && value[i] <= 'f') {
            digit = value[i] - 'a' + 10;
        } else if (value[i] >= 'A' && value[i] <= 'F') {
            digit = value[i] - 'A' + 10;
        } else {
            throw invalid_argument("Invalid character in value string for the given base.");
        }

        if (digit >= base) {
            throw invalid_argument("Digit in value is greater than or equal to the base.");
        }

        result += digit * power;
        power *= base;
    }
    return result;
}

/**
 * @brief 
 * @param points 
 * @return 
 */
long double lagrangeInterpolationAtZero(const vector<Point>& points) {
    long double secret_c = 0.0;
    int k = points.size();

    // Summation part of the Lagrange formula: Σ y_i * L_i(0)
    for (int i = 0; i < k; ++i) {
        long double yi = points[i].y;
        long double xi = points[i].x;
        
        // This will hold the value of the Lagrange basis polynomial L_i(0)
        long double li_at_zero = 1.0;

        // Product part of the formula: Π (-x_j) / (x_i - x_j) for j != i
        for (int j = 0; j < k; ++j) {
            if (i == j) continue; // Skip the case where j equals i

            long double xj = points[j].x;
            li_at_zero *= (0.0 - xj) / (xi - xj);
        }

        secret_c += yi * li_at_zero;
    }

    return secret_c;
}

int main() {
    // --- 1. Read and Parse JSON Input ---
    string filename = "testcase.json";
    ifstream inputFile(filename);
    if (!inputFile.is_open()) {
        cerr << "Error: Could not open file '" << filename << "'" << endl;
        cerr << "Please make sure 'testcase.json' is in the same directory as the executable." << endl;
        system("pause");
        return 1;
    }

    json data;
    try {
        inputFile >> data;
    } catch (json::parse_error& e) {
        cerr << "JSON parsing error: " << e.what() << endl;
        system("pause");
        return 1;
    }

    // --- 2. Extract Data and Decode Y-Values ---
    int k = data["keys"]["k"];
    vector<Point> points;

    for (auto& element : data.items()) {
        string key = element.key();
        json value = element.value();

        if (key == "keys") continue;

        if (points.size() >= k) break;

        try {
            Point p;
            p.x = stoll(key); 
            int base = stoi(value["base"].get<string>());
            string encodedValue = value["value"].get<string>();
            p.y = decodeYValue(encodedValue, base);
            
            points.push_back(p);
            // Use fixed and setprecision to print the large decoded numbers without scientific notation
            cout << "Read and decoded point: (" << p.x << ", " << fixed << setprecision(0) << p.y << ")" << endl;

        } catch (const exception& e) {
            cerr << "Error processing point for key '" << key << "': " << e.what() << endl;
        }
    }
    
    if (points.size() < k) {
        cerr << "Error: Not enough points in the JSON file. Found " 
             << points.size() << ", but require " << k << "." << endl;
        system("pause");
        return 1;
    }

    // --- 3. Find the Secret using Lagrange Interpolation ---
    try {
        long double secret = lagrangeInterpolationAtZero(points);
        long long final_secret = static_cast<long long>(round(secret));

        cout << "\n----------------------------------------" << endl;
        cout << "The calculated secret (c) is: " << final_secret << endl;
        cout << "----------------------------------------" << endl;

    } catch (const exception& e) {
        cerr << "An error occurred during interpolation: " << e.what() << endl;
        return 1;
    }

    system("pause");
    return 0;
}
