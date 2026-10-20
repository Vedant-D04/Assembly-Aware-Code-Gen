#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string S;
    cin >> S;
    
    int n = S.size();
    long long totalSum = 0;
    
    // Iterate over all possible ways to place '+' signs
    for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
        long long currentSum = 0;
        string currentNumber = "";
        
        for (int i = 0; i < n; ++i) {
            currentNumber += S[i];
            
            // Check if we should place a '+' sign here
            if (i < n - 1 && (mask & (1 << i))) {
                currentSum += stoll(currentNumber);
                currentNumber = "";
            }
        }
        
        // Add the last number
        currentSum += stoll(currentNumber);
        
        totalSum += currentSum;
    }
    
    cout << totalSum << endl;
    
    return 0;
}
