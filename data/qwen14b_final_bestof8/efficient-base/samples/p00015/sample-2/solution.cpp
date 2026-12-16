#include <iostream>
#include <string>
#include <vector>

using namespace std;

void addLargeNumbers(const string& num1, const string& num2) {
    int carry = 0;
    string result;
    int i = num1.size() - 1;
    int j = num2.size() - 1;

    while (i >= 0 || j >= 0 || carry) {
        int n1 = (i >= 0) ? num1[i] - '0' : 0;
        int n2 = (j >= 0) ? num2[j] - '0' : 0;
        int sum = n1 + n2 + carry;
        carry = sum / 10;
        result.push_back(char(sum % 10 + '0'));
        i--;
        j--;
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

    while (N--) {
        string num1, num2;
        cin >> num1 >> num2;
        addLargeNumbers(num1, num2);
    }

    return 0;
}
