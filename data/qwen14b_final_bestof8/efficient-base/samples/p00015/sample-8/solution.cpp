#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

string addLargeNumbers(const string& a, const string& b) {
    string result;
    int carry = 0;
    int i = a.size() - 1;
    int j = b.size() - 1;

    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        result.push_back(sum % 10 + '0');
        carry = sum / 10;
    }

    reverse(result.begin(), result.end());
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    cin.ignore();

    while (N--) {
        string num1, num2;
        getline(cin, num1);
        getline(cin, num2);

        string sum = addLargeNumbers(num1, num2);

        if (sum.size() > 80) {
            cout << "overflow\n";
        } else {
            cout << sum << "\n";
        }
    }

    return 0;
}
