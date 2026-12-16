#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Function to add two large numbers represented as strings
string addLargeNumbers(const string& num1, const string& num2) {
    int n1 = num1.size();
    int n2 = num2.size();
    int maxLen = max(n1, n2);
    
    string result;
    int carry = 0;
    
    // Iterate from end to beginning
    for (int i = 0; i < maxLen; ++i) {
        int digit1 = (i < n1) ? num1[n1 - 1 - i] - '0' : 0;
        int digit2 = (i < n2) ? num2[n2 - 1 - i] - '0' : 0;
        
        int sum = digit1 + digit2 + carry;
        result.push_back((sum % 10) + '0');
        carry = sum / 10;
    }
    
    if (carry > 0) {
        result.push_back(carry + '0');
    }
    
    // The result is currently in reverse order
    reverse(result.begin(), result.end());
    return result;
}

int main() {
    int N;
    cin >> N;
    
    vector<pair<string, string>> inputs(N);
    
    // Read all inputs
    for (int i = 0; i < N; ++i) {
        cin >> inputs[i].first >> inputs[i].second;
    }
    
    // Process each input
    for (const auto& [num1, num2] : inputs) {
        string sum = addLargeNumbers(num1, num2);
        if (sum.size() > 80) {
            cout << "overflow" << endl;
        } else {
            cout << sum << endl;
        }
    }
    
    return 0;
}
