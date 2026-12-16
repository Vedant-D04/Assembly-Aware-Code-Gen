#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<int> foodCount(M + 1, 0);
    
    for (int i = 0; i < N; ++i) {
        int K;
        cin >> K;
        vector<int> likedFoods(K);
        for (int j = 0; j < K; ++j) {
            cin >> likedFoods[j];
        }
        
        // Mark the foods liked by this person
        for (int food : likedFoods) {
            foodCount[food]++;
        }
    }
    
    int count = 0;
    for (int i = 1; i <= M; ++i) {
        if (foodCount[i] == N) {
            count++;
        }
    }
    
    cout << count << endl;
    
    return 0;
}
