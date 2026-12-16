#include <iostream>
#include <string>
#include <vector>

using namespace std;

void addLargeNumbers(const string& num1, const string& num2) {
    int n1 = num1.size();
    int n2 = num2.size();
    int maxSize = max(n1, n2) + 1;
    vector<int> result(maxSize, 0);
    int carry = 0;

    for (int i = 0; i < n1 || i < n2; ++i) {
        int digit1 = (i < n1) ? num1[n1 - 1 - i] - '0' : 0;
        int digit2 = (i < n2) ? num2[n2 - 1 - i] - '0' : 0;
        int sum = digit1 + digit2 + carry;
        result[i] = sum % 10;
        carry = sum / 10;
    }
    result[maxSize - 1] = carry;

    if (result[maxSize - 1] == 0 && maxSize > 1) {
        maxSize--;
    }

    if (maxSize > 80) {
        cout << "overflow\n";
    } else {
        for (int i = maxSize - 1; i >= 0; --i) {
            cout << result[i];
        }
        cout << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    while (N--) {
        string num1, num2;
        cin >> num1 >> num2;
        addLargeNumbers(num1, num2);
    }

    return 0;
}
