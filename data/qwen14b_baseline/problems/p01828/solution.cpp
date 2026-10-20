#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

bool canFormCompany(const string& S, const string& T) {
    int n = S.length();
    vector<int> sCount(26, 0);
    vector<int> tCount(26, 0);

    // Count character frequencies in S and T
    for (char c : S) {
        sCount[c - 'a']++;
    }
    for (char c : T) {
        tCount[c - 'a']++;
    }

    // Check if we can form S by mixing characters from S and T
    for (int i = 0; i < 26; ++i) {
        if (sCount[i] + tCount[i] < sCount[i]) {
            return false;
        }
    }

    return true;
}

int main() {
    string S, T;
    cin >> S >> T;

    if (canFormCompany(S, T)) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    return 0;
}
