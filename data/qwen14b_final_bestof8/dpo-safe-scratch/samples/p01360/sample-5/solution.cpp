#include <iostream>
#include <string>

using namespace std;

int main() {
    string s;
    while (cin >> s && s != "#") {
        int n = s.size();
        int left = 0, right = 0;
        int violations = 0;
        bool useLeft = true;

        for (int i = 0; i < n; ++i) {
            int dir = s[i] - '0';
            if (dir == 5) continue;

            int x = (dir - 1) % 3;
            int y = (dir - 1) / 3;

            if (useLeft) {
                if (x == left + 1 || y == right) {
                    violations++;
                    useLeft = !useLeft;
                }
                left = x;
            } else {
                if (x == right - 1 || y == left) {
                    violations++;
                    useLeft = !useLeft;
                }
                right = x;
            }
        }

        cout << violations << endl;
    }
    return 0;
}
