#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

bool compare_items(const string& a, const string& b) {
    int i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        bool is_digit_a = isdigit(a[i]);
        bool is_digit_b = isdigit(b[j]);
        
        if (is_digit_a != is_digit_b) {
            return is_digit_a;
        }
        
        if (is_digit_a) {
            int num_a = 0, num_b = 0;
            while (i < a.size() && isdigit(a[i])) {
                num_a = num_a * 10 + (a[i] - '0');
                i++;
            }
            while (j < b.size() && isdigit(b[j])) {
                num_b = num_b * 10 + (b[j] - '0');
                j++;
            }
            if (num_a != num_b) {
                return num_a < num_b;
            }
        } else {
            if (a[i] != b[j]) {
                return a[i] < b[j];
            }
            i++;
            j++;
        }
    }
    return i >= a.size();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    string s0;
    cin >> n >> s0;
    
    vector<string> files(n);
    for (int i = 0; i < n; ++i) {
        cin >> files[i];
    }
    
    for (const auto& file : files) {
        cout << (compare_items(file, s0) ? '-' : '+') << '\n';
    }
    
    return 0;
}
