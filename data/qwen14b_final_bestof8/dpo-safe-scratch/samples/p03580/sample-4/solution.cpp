#include <iostream>
#include <string>

using namespace std;

int main() {
    int N;
    string s;
    cin >> N >> s;
    
    int operations = 0;
    
    // Iterate through the string
    for (int i = 0; i <= N - 3; ++i) {
        // Check if the current triplet is a valid operation
        if (s[i] == '1' && s[i + 1] == '0' && s[i + 2] == '1') {
            // Perform the operation
            s[i] = '0';
            s[i + 2] = '0';
            s[i + 1] = '1';
            
            // Increment the operation count
            ++operations;
            
            // Since we modified the string, we need to recheck the next triplet
            --i;
        }
    }
    
    // Output the total number of operations
    cout << operations << endl;
    
    return 0;
}
