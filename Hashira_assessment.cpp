#include <bits/stdc++.h>
#include "json.hpp"   // nlohmann JSON library
using json = nlohmann::json;
using namespace std;

long long toDecimal(const string &val, int base) {
    long long result = 0;
    for (char c : val) {
        int digit;
        if (isdigit(c)) digit = c - '0';
        else digit = 10 + (tolower(c) - 'a');
        result = result * base + digit;
    }
    return result;
}

vector<long long> multiplyPoly(const vector<long long>& poly, long long root) {
    vector<long long> result(poly.size() + 1, 0);
    for (size_t i = 0; i < poly.size(); i++) {
        result[i] += -root * poly[i];
        result[i+1] += poly[i];
    }
    return result;
}

int main() {
    // Example: read JSON from stdin
    string input, line;
    while (getline(cin, line)) input += line;
    json j = json::parse(input);

    int n = j["keys"]["n"];
    int k = j["keys"]["k"];

    vector<long long> roots;
    for (int i = 1; i <= n; i++) {
        if (j.contains(to_string(i))) {
            int base = stoi(j[to_string(i)]["base"].get<string>());
            string value = j[to_string(i)]["value"];
            roots.push_back(toDecimal(value, base));
        }
    }

    // Use first k roots
    vector<long long> poly = {1};  // polynomial starts with 1
    for (int i = 0; i < k; i++) {
        poly = multiplyPoly(poly, roots[i]);
    }

    // Print coefficients
    cout << "Polynomial coefficients (lowest degree to highest):\n";
    for (auto c : poly) cout << c << " ";
    cout << endl;
}
