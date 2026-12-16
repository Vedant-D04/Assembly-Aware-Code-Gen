#include <iostream>
#include <string>
#include <vector>

using namespace std;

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
        result = char(sum % 10 + '0') + result;
        i--;
        j--;
    }

    return result;
}

int main() {
    int N;
    cin >> N;

    vector<string> results;
    for (int k = 0; k < N; ++k) {
        string num1, num2;
        cin >> num1 >> num2;

        if (num1.size() > 80 || num2.size() > 80) {
            results.push_back("overflow");
            continue;
        }

        string sum = addLargeNumbers(num1, num2);
        if (sum.size() > 80) {
            results.push_back("overflow");
        } else {
            results.push_back(sum);
        }
    }

    for (const string& result : results) {
        cout << result << endl;
    }

    return 0;
}
