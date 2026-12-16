#include <iostream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

int main() {
    while (true) {
        int x, y;
        cin >> x >> y;
        if (x == 0 && y == 0)
            break;

        vector<int> remainder(1, x);
        vector<int> seen(remainder.size(), -1);

        int i = 0;
        while (i < remainder.size()) {
            if (seen[remainder[i]] != -1) {
                string result = "";
                int j = i - seen[remainder[i]];
                while (j > 0) {
                    result += to_string(remainder[j]);
                    --j;
                }
                cout << remainder.size() - seen[remainder[i]] - 1 << " " << result.length() << endl;
                break;
            }
            seen[remainder[i]] = i;
            remainder.push_back((remainder[i] * 10) % y);
            ++i;
        }

        if (i == remainder.size())
            cout << "0 0" << endl;
    }

    return 0;
}
