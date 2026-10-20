#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<pair<int, int>> words(N);
    for (int i = 0; i < N; ++i) {
        cin >> words[i].first >> words[i].second;
    }
    
    // Sort words based on their positions
    sort(words.begin(), words.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        return a.second < b.second;
    });
    
    int total_cost = 0;
    for (int i = 0; i < N; ++i) {
        if (words[i].second != -1) {
            total_cost += abs(i - words[i].second);
        }
    }
    
    cout << total_cost << endl;
    
    return 0;
}
