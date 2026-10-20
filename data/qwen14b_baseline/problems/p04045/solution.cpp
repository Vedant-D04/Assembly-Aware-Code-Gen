#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

bool containsDislikedDigit(const string& num, const vector<int>& dislikedDigits) {
    for (char c : num) {
        if (find(dislikedDigits.begin(), dislikedDigits.end(), c - '0') != dislikedDigits.end()) {
            return true;
        }
    }
    return false;
}

int main() {
    int N, K;
    cin >> N >> K;
    vector<int> dislikedDigits(K);
    for (int i = 0; i < K; ++i) {
        cin >> dislikedDigits[i];
    }

    string num = to_string(N);
    while (true) {
        if (!containsDislikedDigit(num, dislikedDigits)) {
            cout << num << endl;
            return 0;
        }
        ++N;
        num = to_string(N);
    }

    return 0;
}
