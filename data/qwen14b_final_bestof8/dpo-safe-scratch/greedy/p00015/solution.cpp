#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

string addLargeNumbers(const string& num1, const string& num2) {
    int n1 = num1.size();
    int n2 = num2.size();
    string result;
    int carry = 0;
    
    int i = n1 - 1, j = n2 - 1;
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += num1[i--] - '0';
        if (j >= 0) sum += num2[j--] - '0';
        carry = sum / 10;
        result.push_back(sum % 10 + '0');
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
