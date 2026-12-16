#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, Z, W;
    cin >> N >> Z >> W;
    
    vector<int> deck(N);
    for (int i = 0; i < N; ++i) {
        cin >> deck[i];
    }
    
    // If there's only one card, the score is simply |deck[0] - Z| or |deck[0] - W|
    if (N == 1) {
        cout << abs(deck[0] - Z) << endl;
        return 0;
    }
    
    // Initialize the maximum score
    int max_score = abs(W - deck[N-1]);
    
    // Iterate over possible positions where X can draw cards
    for (int i = 0; i < N-1; ++i) {
        // X draws cards from 0 to i
        int x_card = deck[i];
        
        // Y draws the remaining cards from i+1 to N-1
        int y_card = deck[N-1];
        
        // Calculate the score if X and Y draw these cards
        int score = abs(x_card - y_card);
        
        // Update the maximum score
        max_score = max(max_score, score);
    }
    
    cout << max_score << endl;
    return 0;
}
