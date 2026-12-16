#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    while (N--) {
        string num1, num2;
        cin >> num1 >> num2;

        if (num1.size() > 80 || num2.size() > 80) {
            cout << "overflow\n";
            continue;
        }

        int carry = 0;
        string result;
        int i = num1.size() - 1, j = num2.size() - 1;

        while (i >= 0 || j >= 0 || carry) {
            int n1 = (i >= 0) ? num1[i--] - '0' : 0;
            int n2 = (j >= 0) ? num2[j--] - '0' : 0;
            int sum = n1 + n2 + carry;
            carry = sum / 10;
            result += to_string(sum % 10);
        }

        if (result.size() > 80) {
            cout << "overflow\n";
        } else {
            reverse(result.begin(), result.end());
            cout << result << "\n";
        }
    }

    return 0;
}
