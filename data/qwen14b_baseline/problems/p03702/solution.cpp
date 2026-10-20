#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, A, B;
    cin >> N >> A >> B;
    
    vector<long long> healths(N);
    for (int i = 0; i < N; ++i) {
        cin >> healths[i];
    }
    
    // Sort healths in descending order
    sort(healths.begin(), healths.end(), greater<long long>());
    
    long long explosions = 0;
    for (long long health : healths) {
        if (health <= 0) continue;
        long long needed_explosions = (health + A - 1) / A; // Ceiling division
        explosions += needed_explosions;
        health -= needed_explosions * A;
        
        // Distribute the remaining health to other monsters
        for (int j = 0; j < N; ++j) {
            if (j != i && healths[j] > 0) {
                long long reduce = min(health, B);
                healths[j] -= reduce;
                health -= reduce;
            }
        }
    }
    
    cout << explosions << endl;
    return 0;
}
