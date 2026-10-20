#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string N;
    cin >> N;
    
    int count = 0;
    int current_sum = 0;
    
    for (char c : N) {
        int digit = c - '0';
        if (digit < current_sum % 10) {
            count++;
            current_sum = 0;
        }
        current_sum = current_sum * 10 + digit;
    }
    
    cout << count + 1 << endl;
    
    return 0;
}
