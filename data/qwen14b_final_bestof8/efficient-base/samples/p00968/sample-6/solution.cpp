#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<string> files(n + 1);
    for (int i = 0; i <= n; ++i) {
        cin >> files[i];
    }

    auto compare_items = [](const string& a, const string& b) {
        int i = 0, j = 0;
        while (i < a.size() || j < b.size()) {
            if (i == a.size()) return true;
            if (j == b.size()) return false;

            bool is_digit_a = isdigit(a[i]);
            bool is_digit_b = isdigit(b[j]);

            if (is_digit_a && is_digit_b) {
                int num_a = 0, num_b = 0;
                while (i < a.size() && isdigit(a[i])) {
                    num_a = num_a * 10 + (a[i] - '0');
                    ++i;
                }
                while (j < b.size() && isdigit(b[j])) {
                    num_b = num_b * 10 + (b[j] - '0');
                    ++j;
                }
                if (num_a != num_b) return num_a < num_b;
            } else if (is_digit_a) {
                return true;
            } else if (is_digit_b) {
                return false;
            } else {
                if (a[i] != b[j]) return a[i] < b[j];
                ++i;
                ++j;
            }
        }
        return false;
    };

    for (int i = 1; i <= n; ++i) {
        cout << (compare_items(files[i], files[0]) ? '-' : '+') << '\n';
    }

    return 0;
}
