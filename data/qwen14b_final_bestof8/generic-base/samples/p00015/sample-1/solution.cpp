#include <iostream>
#include <string>
#include <vector>

using namespace std;

void addStrings(const string& a, const string& b, string& result) {
    int carry = 0;
    result.clear();
    int i = a.size() - 1, j = b.size() - 1;
    
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        result.push_back(sum % 10 + '0');
        carry = sum / 10;
    }
    
    reverse(result.begin(), result.end());
}

int main() {
    int N;
    cin >> N;
    
    while (N--) {
        string a, b;
        cin >> a >> b;
        
        if (a.size() > 80 || b.size() > 80) {
            cout << "overflow\n";
            continue;
        }
        
        string result;
        addStrings(a, b, result);
        
        if (result.size() > 80) {
            cout << "overflow\n";
        } else {
            cout << result << "\n";
        }
    }
    
    return 0;
}
