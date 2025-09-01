#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include "json.hpp"

using namespace std;
using json = nlohmann::json;

long long toDecimal(const string &val, int base) {
    long long result = 0;
    for (char c : val) {
        int digit;
        if (isdigit(c)) digit = c - '0';
        else if (isalpha(c)) digit = 10 + (tolower(c) - 'a');
        else throw runtime_error("Invalid digit");

        if (digit >= base) throw runtime_error("Digit out of range for base");
        result = result * base + digit;
    }
    return result;
}

int main() {
    string filename;
    cout << "Enter JSON filename: ";
    cin >> filename;

    ifstream in(filename);
    if (!in) {
        cerr << "Error: could not open file " << filename << "\n";
        return 1;
    }

    json j;
    in >> j;

    int n = j["keys"]["n"];
    int k = j["keys"]["k"];
    int degree = k - 1;

    vector<long long> roots;
    for (auto it = j.begin(); it != j.end(); ++it) {
        if (it.key() == "keys") continue;
        int base = stoi(it.value()["base"].get<string>());
        string value = it.value()["value"];
        long long dec = toDecimal(value, base);
        roots.push_back(dec);
    }

    sort(roots.begin(), roots.end());
    vector<long long> useRoots(roots.begin(), roots.begin() + degree);

    cout << "Using roots: ";
    for (auto r : useRoots) cout << r << " ";
    cout << "\n";

    vector<long long> coeffs = {1};

    for (long long r : useRoots) {
        vector<long long> newCoeff(coeffs.size() + 1, 0);
        for (size_t i = 0; i < coeffs.size(); i++) {
            newCoeff[i] += -r * coeffs[i];
            newCoeff[i + 1] += coeffs[i];
        }
        coeffs = newCoeff;
    }

    cout << "Polynomial coefficients (constant term first):\n";
    for (size_t i = 0; i < coeffs.size(); i++) {
        cout << "a" << i << " = " << coeffs[i] << "\n";
    }

    return 0;
}