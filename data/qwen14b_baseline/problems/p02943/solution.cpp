#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

string reverseString(const string& s) {
    string reversed = s;
    reverse(reversed.begin(), reversed.end());
    return reversed;
}

string concatenateStrings(const string& s1, const string& s2) {
    return s1 + s2;
}

string findLexicographicallySmallestString(int N, int K, const string& S) {
    if (K == 1) {
        string T = reverseString(S);
        string U = concatenateStrings(S, T);
        string result = S;
        for (int i = 0; i <= N; ++i) {
            string candidate = U.substr(i, N);
            if (candidate < result) {
                result = candidate;
            }
        }
        return result;
    } else {
        // For large K, the string will eventually become the lexicographically smallest string
        // which is "a" repeated N times.
        return string(N, 'a');
    }
}

int main() {
    int N, K;
    string S;
    cin >> N >> K >> S;
    
    string result = findLexicographicallySmallestString(N, K, S);
    cout << result << endl;
    
    return 0;
}
