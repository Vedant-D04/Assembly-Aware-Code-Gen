#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int Q;
    cin >> Q;
    
    while (Q--) {
        long long A, B;
        cin >> A >> B;
        
        // Calculate the score of Takahashi
        long long takahashi_score = A * B;
        
        // The maximum number of participants with a smaller score
        // is the sum of the ranks in both contests minus 1 (Takahashi himself)
        long long max_smaller_score_participants = (A - 1) + (B - 1);
        
        cout << max_smaller_score_participants << endl;
    }
    
    return 0;
}
