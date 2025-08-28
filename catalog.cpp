#include <bits/stdc++.h>
using namespace std;

// Decode number string from given base → decimal
long long decodeBaseValue(const string &num, int base) {
    long long val = 0;
    for (char c : num) {
        int digit = (isdigit(c) ? c - '0' : toupper(c) - 'A' + 10);
        val = val * base + digit;
    }
    return val;
}

// Lagrange interpolation at x=0 → gives constant term c
double lagrangeAtZero(const vector<long long> &x, const vector<long long> &y) {
    int n = x.size();
    double result = 0.0;
    for (int i = 0; i < n; i++) {
        double term = y[i];
        for (int j = 0; j < n; j++) {
            if (i != j) {
                term *= (0.0 - x[j]) / (x[i] - x[j]);
            }
        }
        result += term;
    }
    return result;
}

int main() {
    ifstream file("input.json");
    if (!file.is_open()) {
        cerr << "Error: input.json not found!" << endl;
        return 1;
    }
    cout << "✓ input.json opened successfully\n";

    string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();

    // Remove spaces and newlines
    content.erase(remove_if(content.begin(), content.end(), ::isspace), content.end());

    int n = 0, k = 0;
    vector<long long> xVals, yVals;

    // Extract n
    size_t posn = content.find("\"n\":");
    if (posn != string::npos) {
        size_t comma = content.find(",", posn);
        n = stoi(content.substr(posn + 4, comma - (posn + 4)));
        cout << "Read n = " << n << endl;
    }

    // Extract k
    size_t posk = content.find("\"k\":");
    if (posk != string::npos) {
        size_t comma = content.find("}", posk);
        k = stoi(content.substr(posk + 4, comma - (posk + 4)));
        cout << "Read k = " << k << endl;
    }

    // Parse all "x":{"base":"B","value":"V"}
    size_t pos = 0;
    while ((pos = content.find("\"base\"", pos)) != string::npos) {
        // Backtrack to find the key (x)
        size_t keyStart = content.rfind("\"", pos - 2);
        size_t keyEnd = content.find("\"", keyStart + 1);
        long long x = stoll(content.substr(keyStart + 1, keyEnd - keyStart - 1));

        // Extract base
        size_t bpos = content.find("\"base\":\"", pos);
        size_t bend = content.find("\"", bpos + 8);
        int base = stoi(content.substr(bpos + 8, bend - (bpos + 8)));

        // Extract value
        size_t vpos = content.find("\"value\":\"", bend);
        size_t vend = content.find("\"", vpos + 9);
        string valStr = content.substr(vpos + 9, vend - (vpos + 9));
        long long y = decodeBaseValue(valStr, base);

        xVals.push_back(x);
        yVals.push_back(y);

        pos = vend;
    }

    if (xVals.empty()) {
        cerr << "⚠ No roots found in input.json" << endl;
        return 1;
    }

    // Use only first k points
    vector<long long> x(xVals.begin(), xVals.begin() + k);
    vector<long long> y(yVals.begin(), yVals.begin() + k);

    // Compute secret constant
    double c = lagrangeAtZero(x, y);

    cout << "Secret constant c = " << llround(c) << endl;
    return 0;
}
