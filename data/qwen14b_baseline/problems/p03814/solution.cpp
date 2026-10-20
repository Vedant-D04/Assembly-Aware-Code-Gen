#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    
    int n = s.size();
    int firstA = -1, lastZ = -1;
    
    // Find the first occurrence of 'A' and the last occurrence of 'Z'
    for (int i = 0; i < n; ++i) {
        if (s[i] == 'A' && firstA == -1) {
            firstA = i;
        }
        if (s[i] == 'Z') {
            lastZ = i;
        }
    }
    
    // If 'A' comes after 'Z', we need to find the longest segment
    if (firstA > lastZ) {
        int maxLength = 0;
        for (int i = 0; i < n; ++i) {
            if (s[i] == 'A') {
                int j = i;
                while (j < n && s[j] != 'Z') {
                    ++j;
                }
                if (j < n && s[j] == 'Z') {
                    maxLength = max(maxLength, j - i + 1);
                }
            }
        }
        cout << maxLength << endl;
    } else {
        // If 'A' comes before 'Z', the length is simply lastZ - firstA + 1
        cout << lastZ - firstA + 1 << endl;
    }
    
    return 0;
}
