#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<pair<int, int>> red(N);
    vector<pair<int, int>> blue(N);
    
    for(int i = 0; i < N; ++i) {
        cin >> red[i].first >> red[i].second;
    }
    for(int i = 0; i < N; ++i) {
        cin >> blue[i].first >> blue[i].second;
    }
    
    // Sort red points by x-coordinate
    sort(red.begin(), red.end());
    
    // Sort blue points by x-coordinate
    sort(blue.begin(), blue.end());
    
    int max_pairs = 0;
    int j = 0;
    
    // For each red point, find the smallest blue point that can form a friendly pair
    for(int i = 0; i < N; ++i) {
        while(j < N && (blue[j].first <= red[i].first || blue[j].second <= red[i].second)) {
            ++j;
        }
        if(j < N) {
            ++max_pairs;
            ++j;
        }
    }
    
    cout << max_pairs << endl;
    
    return 0;
}
