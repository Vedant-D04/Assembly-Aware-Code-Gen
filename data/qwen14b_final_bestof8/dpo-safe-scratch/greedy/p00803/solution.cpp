#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

int main() {
    vector<int> cubes;
    vector<int> tetrahedrons;
    
    // Precompute all possible cubic numbers up to 151200
    for (int i = 0; i * i * i <= 151200; ++i) {
        cubes.push_back(i * i * i);
    }
    
    // Precompute all possible tetrahedral numbers up to 151200
    for (int i = 0; i * (i + 1) * (i + 2) / 6 <= 151200; ++i) {
        tetrahedrons.push_back(i * (i + 1) * (i + 2) / 6);
    }
    
    int n;
    while (cin >> n && n != 0) {
        int maxFuel = 0;
        
        // Check all combinations of cubic and tetrahedral numbers
        for (int cube : cubes) {
            if (cube > n) break;
            for (int tetra : tetrahedrons) {
                if (cube + tetra > n) break;
                maxFuel = max(maxFuel, cube + tetra);
            }
        }
        
        cout << maxFuel << endl;
    }
    
    return 0;
}
