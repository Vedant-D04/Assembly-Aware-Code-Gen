#include <iostream>
#include <vector>
using namespace std;

int main() {
    int a, b;
    while (cin >> a >> b, a) {
        vector<int> s(1000000, -1); // Smaller array to store seen remainders
        int c = 0;
        int g = __gcd(a, b);
        a /= g;
        b /= g;
        while (s[a] == -1) {
            s[a] = c++;
            a = (a * 10) % b;
        }
        if (a != 0) c++;
        cout << s[a] << ' ' << c - s[a] << '\n';
    }
}
