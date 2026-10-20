#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool areIdentical(const string& s1, const string& s2) {
    return s1 == s2;
}

bool areClose(const string& s1, const string& s2) {
    if (s1.size() != s2.size()) return false;

    vector<string> literals1, literals2;
    string currentLiteral;
    bool insideLiteral = false;

    for (char c : s1) {
        if (c == '"') {
            if (insideLiteral) {
                literals1.push_back(currentLiteral);
                currentLiteral.clear();
            }
            insideLiteral = !insideLiteral;
        } else if (insideLiteral) {
            currentLiteral += c;
        }
    }

    insideLiteral = false;
    currentLiteral.clear();

    for (char c : s2) {
        if (c == '"') {
            if (insideLiteral) {
                literals2.push_back(currentLiteral);
                currentLiteral.clear();
            }
            insideLiteral = !insideLiteral;
        } else if (insideLiteral) {
            currentLiteral += c;
        }
    }

    if (literals1.size() != literals2.size()) return false;

    int diffCount = 0;
    for (size_t i = 0; i < literals1.size(); ++i) {
        if (literals1[i] != literals2[i]) {
            ++diffCount;
            if (diffCount > 1) return false;
        }
    }

    return true;
}

int main() {
    string s1, s2;
    while (getline(cin, s1)) {
        if (s1 == ".") break;
        getline(cin, s2);

        if (areIdentical(s1, s2)) {
            cout << "IDENTICAL" << endl;
        } else if (areClose(s1, s2)) {
            cout << "CLOSE" << endl;
        } else {
            cout << "DIFFERENT" << endl;
        }
    }
    return 0;
}
