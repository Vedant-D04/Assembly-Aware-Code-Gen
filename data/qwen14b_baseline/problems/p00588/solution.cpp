#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    int T;
    cin >> T;
    
    while (T--) {
        int N;
        cin >> N;
        
        string books;
        cin >> books;
        
        vector<int> positions;
        for (int i = 0; i < 4 * N; ++i) {
            if (books[i] == 'Y') {
                positions.push_back(i);
            }
        }
        
        int min_cost = 0;
        for (size_t i = 0; i < positions.size(); ++i) {
            int current_position = positions[i];
            int next_position = (i + 1 < positions.size()) ? positions[i + 1] : 4 * N - 1;
            
            // Calculate the cost to move from current_position to next_position
            int cost = abs(next_position - current_position) / 2.0;
            min_cost += cost;
        }
        
        cout << min_cost << endl;
    }
    
    return 0;
}
