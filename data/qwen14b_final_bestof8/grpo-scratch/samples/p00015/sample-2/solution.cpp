#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Function to add two large numbers represented as strings
string addLargeNumbers(const string& num1, const string& num2) {
    int n1 = num1.size();
    int n2 = num2.size();
    int carry = 0;
    string result;

    int i = n1 - 1, j = n2 - 1;
    while (i >= 0 || j >= 0 || carry) {
        int digit1 = (i >= 0) ? num1[i] - '0' : 0;
        int digit2 = (j >= 0) ? num2[j] - '0' : 0;
        int sum = digit1 + digit2 + carry;
        carry = sum / 10;
        result.push_back(char(sum % 10 + '0'));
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

    // Read all datasets
    for (int i = 0; i < N; ++i) {
        cin >> datasets[i].first >> datasets[i].second;
    }

    // Process each dataset
    for (const auto& dataset : datasets) {
        const string& num1 = dataset.first;
        const string& num2 = dataset.second;

        string sum = addLargeNumbers(num1, num2);

        // Check if the result has more than 80 digits
        if (sum.size() > 80) {
            cout << "overflow" << endl;
        } else {
            cout << sum << endl;
        }
    }

    return 0;
}
