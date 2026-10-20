#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    string S_prime, T;
    cin >> S_prime >> T;
    
    int n = S_prime.size();
    int m = T.size();
    
    vector<int> positions;
    for (int i = 0; i <= n - m; ++i) {
        bool match = true;
        for (int j = 0; j < m; ++j) {
            if (S_prime[i + j] != '?' && S_prime[i + j] != T[j]) {
                match = false;
                break;
            }
        }
        if (match) {
            positions.push_back(i);
        }
    }
    
    if (positions.empty()) {
        cout << "UNRESTORABLE" << endl;
        return 0;
    }
    
    string result(n, 'z');
    for (int pos : positions) {
        string candidate = S_prime;
        for (int j = 0; j < m; ++j) {
            candidate[pos + j] = T[j];
        }
        if (candidate < result) {
            result = candidate;
        }
    }
    
    for (char &c : result) {
        if (c == '?') {
            c = 'a';
        }
    }
    
    cout << result << endl;
    return 0;
}
