#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<pair<int, int>> dishes(N);
    for(int i = 0; i < N; ++i) {
        cin >> dishes[i].first >> dishes[i].second;
    }
    
    // Calculate the difference for each dish
    for(auto &dish : dishes) {
        dish.first -= dish.second;
    }
    
    // Sort the differences in descending order
    sort(dishes.begin(), dishes.end(), [](const pair<int, int> &a, const pair<int, int> &b) {
        return a.first > b.first;
    });
    
    long long takahashi_happiness = 0;
    long long aoki_happiness = 0;
    
    // Takahashi starts, so he gets the odd indexed differences (0-based)
    // Aoki gets the even indexed differences
    for(int i = 0; i < N; ++i) {
        if(i % 2 == 0) {
            takahashi_happiness += dishes[i].first;
        } else {
            aoki_happiness += dishes[i].first;
        }
    }
    
    cout << takahashi_happiness - aoki_happiness << endl;
    
    return 0;
}
