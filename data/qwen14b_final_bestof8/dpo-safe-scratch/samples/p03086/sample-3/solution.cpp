#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    
    int maxLength = 0;
    int currentLength = 0;
    
    for (char c : s) {
        if (c == 'A' || c == 'C' || c == 'G' || c == 'T') {
            currentLength++;
            maxLength = max(maxLength, currentLength);
        } else {
            currentLength = 0;
        }
    }
    
    cout << maxLength << endl;
    return 0;
}
