#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Function to add two large numbers represented as strings
string addLargeNumbers(const string& num1, const string& num2) {
    string result;
    int carry = 0;
    int i = num1.size() - 1;
    int j = num2.size() - 1;

    while (i >= 0 || j >= 0 || carry) {
        int digit1 = (i >= 0) ? num1[i] - '0' : 0;
        int digit2 = (j >= 0) ? num2[j] - '0' : 0;
        int sum = digit1 + digit2 + carry;
        carry = sum / 10;
        result.push_back(sum % 10 + '0');
        i--;
        j--;
    }

    reverse(result.begin(), result.end());
    return result;
}

int main() {
    int N;
    cin >> N;

    for (int i = 0; i < N; ++i) {
        string num1, num2;
        cin >> num1 >> num2;

        if (num1.size() > 80 || num2.size() > 80) {
            cout << "overflow" << endl;
            continue;
        }

        string sum = addLargeNumbers(num1, num2);

        if (sum.size() > 80) {
            cout << "overflow" << endl;
        } else {
            cout << sum << endl;
        }
    }

    return 0;
}
