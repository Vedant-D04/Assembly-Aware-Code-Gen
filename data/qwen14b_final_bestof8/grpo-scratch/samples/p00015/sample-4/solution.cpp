#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

string addLargeNumbers(const string& num1, const string& num2) {
    int n1 = num1.size(), n2 = num2.size();
    int carry = 0;
    string result;
    
    for (int i = 0; i < n1 || i < n2; ++i) {
        int d1 = (i < n1) ? num1[n1 - 1 - i] - '0' : 0;
        int d2 = (i < n2) ? num2[n2 - 1 - i] - '0' : 0;
        int sum = d1 + d2 + carry;
        carry = sum / 10;
        result.push_back(char(sum % 10 + '0'));
    }
    
    if (carry) {
        result.push_back('1');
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
        
        string sum = addLargeNumbers(num1, num2);
        
        if (sum.size() > 80) {
            cout << "overflow" << endl;
        } else {
            cout << sum << endl;
        }
    }
    
    return 0;
}
