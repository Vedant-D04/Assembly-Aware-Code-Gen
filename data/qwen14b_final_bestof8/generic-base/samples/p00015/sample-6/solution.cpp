#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    int N;
    cin >> N;
    while (N--) {
        string a, b;
        cin >> a >> b;
        if (a.size() > 80 || b.size() > 80) {
            cout << "overflow\n";
            continue;
        }
        
        vector<int> result(max(a.size(), b.size()) + 1, 0);
        int carry = 0;
        int i = a.size() - 1, j = b.size() - 1, k = 0;
        
        while (i >= 0 || j >= 0) {
            int x = (i >= 0) ? a[i--] - '0' : 0;
            int y = (j >= 0) ? b[j--] - '0' : 0;
            int sum = x + y + carry;
            result[k++] = sum % 10;
            carry = sum / 10;
        }
        
        if (carry) {
            result[k++] = carry;
        }
        
        if (result.size() > 80) {
            cout << "overflow\n";
        } else {
            bool leading_zero = true;
            for (int p = k - 1; p >= 0; --p) {
                if (leading_zero && result[p] == 0) continue;
                leading_zero = false;
                cout << result[p];
            }
            cout << "\n";
        }
    }
    return 0;
}
