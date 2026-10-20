#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

int main() {
    vector<int> squares;
    for (int i = 1; i <= 1118; ++i) { // 1118^2 < 2^15
        squares.push_back(i * i);
    }

    int n;
    while (cin >> n && n != 0) {
        int count = 0;
        for (int a = 0; squares[a] <= n; ++a) {
            for (int b = a; squares[b] <= n - squares[a]; ++b) {
                for (int c = b; squares[c] <= n - squares[a] - squares[b]; ++c) {
                    int d = sqrt(n - squares[a] - squares[b] - squares[c]);
                    if (d >= c && squares[d] == n - squares[a] - squares[b] - squares[c]) {
                        ++count;
                    }
                }
            }
        }
        cout << count << endl;
    }
    return 0;
}
