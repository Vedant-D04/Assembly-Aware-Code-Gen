#include <iostream>
#include <vector>
#include <string>

using namespace std;

void addLargeNumbers(const string& a, const string& b) {
    int carry = 0;
    string result;
    int i = a.size() - 1;
    int j = b.size() - 1;

    while (i >= 0 || j >= 0 || carry) {
        int digitA = (i >= 0) ? a[i--] - '0' : 0;
        int digitB = (j >= 0) ? b[j--] - '0' : 0;
        int sum = digitA + digitB + carry;
        carry = sum / 10;
        result.push_back(sum % 10 + '0');
    }

    if (result.size() > 80) {
        cout << "overflow\n";
    } else {
        reverse(result.begin(), result.end());
        cout << result << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    for (int i = 0; i < N; ++i) {
        string num1, num2;
        cin >> num1 >> num2;
        addLargeNumbers(num1, num2);
    }

    return 0;
}
