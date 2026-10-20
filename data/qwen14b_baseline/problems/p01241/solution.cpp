#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

int main() {
    int caseNumber = 0;
    while (true) {
        int N, M;
        cin >> N >> M;
        if (N == 0 && M == 0) break;
        
        caseNumber++;
        
        // Calculate the minimum number of turns required
        int turns = 0;
        int currentWins = 0;
        while (currentWins < M) {
            turns++;
            currentWins = pow(2, turns) - 1;
        }
        
        cout << "Case " << caseNumber << ": " << turns << endl;
    }
    
    return 0;
}
