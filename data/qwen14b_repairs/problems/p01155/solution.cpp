#include <climits>
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

int main() {
    int a, b;
    while (cin >> a >> b) {
        if (a == 0 && b == 0) break;
        
        vector<int> factorsA, factorsB;
        
        // Find factors of a
        for (int i = 1; i <= sqrt(a); ++i) {
            if (a % i == 0) {
                factorsA.push_back(i);
                if (i != a / i) factorsA.push_back(a / i);
            }
        }
        
        // Find factors of b
        for (int i = 1; i <= sqrt(b); ++i) {
            if (b % i == 0) {
                factorsB.push_back(i);
                if (i != b / i) factorsB.push_back(b / i);
            }
        }
        
        int minSum = INT_MAX;
        
        // Iterate over all pairs of factors
        for (int i = 0; i < factorsA.size(); ++i) {
            for (int j = 0; j < factorsB.size(); ++j) {
                int a1 = factorsA[i];
                int a2 = a / a1;
                int b1 = factorsB[j];
                int b2 = b / b1;
                
                vector<int> seq = {a1, a2, b1, b2};
                sort(seq.begin(), seq.end());
                
                int sumOfSquares = (seq[1] - seq[0]) * (seq[1] - seq[0]) +
                                  (seq[2] - seq[1]) * (seq[2] - seq[1]) +
                                  (seq[3] - seq[2]) * (seq[3] - seq[2]);
                
                minSum = min(minSum, sumOfSquares);
            }
        }
        
        cout << minSum << endl;
    }
    
    return 0;
}
