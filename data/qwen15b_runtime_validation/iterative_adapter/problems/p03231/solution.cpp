#include <iostream>
#include <string>
#include <algorithm>
#include <numeric>

using namespace std;

bool isGood(string& s, string& t) {
    int n = s.size(), m = t.size();
    int l = gcd(n, m);
    
    // Check if L is divisible by both N and M
    if (l == 0 || n % l != 0 || m % l != 0) return false;
    
    // Concatenate the required substrings
    string concatenatedS = "";
    string concatenatedT = "";
    for (int i = 0; i < n / l; ++i) {
        concatenatedS += s.substr(i * l, l);
        concatenatedT += t.substr(i * l, l);
    }
    
    // Check if concatenatedS equals S and concatenatedT equals T
    return concatenatedS == s && concatenatedT == t;
}

int main() {
    int n, m;
    cin >> n >> m;
    string s, t;
    cin >> s >> t;
    
    if (!isGood(s, t)) {
        cout << -1 << endl;
    } else {
        cout << n * m << endl;
    }
    
    return 0;
}
