#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int N;
    cin >> N;
    while (N--) {
        string num1, num2;
        cin >> num1 >> num2;
        
        // Make sure num1 is the longer number
        if (num1.size() < num2.size()) swap(num1, num2);
        
        int carry = 0;
        string result;
        int i = num1.size() - 1, j = num2.size() - 1;
        
        while (i >= 0 || j >= 0 || carry) {
            int digit1 = (i >= 0) ? num1[i] - '0' : 0;
            int digit2 = (j >= 0) ? num2[j] - '0' : 0;
            int sum = digit1 + digit2 + carry;
            
            if (sum >= 10) carry = 1;
            else carry = 0;
            
            result.push_back(sum % 10 + '0');
            
            if (i >= 0) i--;
            if (j >= 0) j--;
        }
        
        // Check for overflow
        if (result.size() > 80) {
            cout << "overflow" << endl;
        } else {
            reverse(result.begin(), result.end());
            cout << result << endl;
        }
    }
    return 0;
}
