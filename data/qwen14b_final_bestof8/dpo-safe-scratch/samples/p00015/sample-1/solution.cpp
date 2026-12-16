#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

string addStrings(const string& num1, const string& num2) {
    string result;
    int carry = 0;
    int i = num1.size() - 1;
    int j = num2.size() - 1;

    while (i >= 0 || j >= 0 || carry) {
        int n1 = i >= 0 ? num1[i] - '0' : 0;
        int n2 = j >= 0 ? num2[j] - '0' : 0;
        int sum = n1 + n2 + carry;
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

    while (N--) {
        string num1, num2;
        cin >> num1 >> num2;

        if (num1.size() > 80 || num2.size() > 80) {
            cout << "overflow" << endl;
            continue;
        }

        string sum = addStrings(num1, num2);

        if (sum.size() > 80) {
            cout << "overflow" << endl;
        } else {
            cout << sum << endl;
        }
    }

    return 0;
}
