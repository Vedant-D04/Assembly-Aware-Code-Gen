#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string input;
    while (cin >> input && input != "#") {
        int n = input.size();
        vector<int> dp(n, 0);
        int count = 0;

        for (int i = 1; i < n; ++i) {
            if (input[i] == input[i - 1]) {
                count++;
            }
        }

        cout << count << endl;
    }
    return 0;
}
