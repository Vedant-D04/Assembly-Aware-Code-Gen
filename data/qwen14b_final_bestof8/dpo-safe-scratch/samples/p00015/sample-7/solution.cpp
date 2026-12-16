#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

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
        result += to_string(sum % 10);
        i--;
        j--;
    }

    reverse(result.begin(), result.end());
    return result;
}

int main() {
    int N;
    cin >> N;
    vector<pair<string, string>> datasets(N);

    for (int i = 0; i < N; ++i) {
        cin >> datasets[i].first >> datasets[i].second;
    }

    for (const auto& [num1, num2] : datasets) {
        string sum = addLargeNumbers(num1, num2);
        if (sum.size() > 80) {
            cout << "overflow" << endl;
        } else {
            cout << sum << endl;
        }
    }

    return 0;
}
