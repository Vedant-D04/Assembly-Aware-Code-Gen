#include <bits/stdc++.h>
using namespace std;

bool isSubsequence(string &s, string &t) {
    int j = 0;
    for (int i = 0; i < s.size() && j < t.size(); i++) {
        if (s[i] == t[j]) {
            j++;
        }
    }
    return j == t.size();
}

long long solve(string &s, string &t) {
    long long i = 1;
    while (true) {
        string s_prime = "";
        for (long long j = 0; j < i; j++) {
            s_prime += s;
        }
        if (isSubsequence(s_prime, t)) {
            return i;
        }
        i++;
    }
}

int main(){
    string s, t;
    cin >> s >> t;
    cout << solve(s, t);
}
