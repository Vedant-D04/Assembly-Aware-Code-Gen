#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool checkConsistency(const vector<pair<int, int>>& info) {
    sort(info.begin(), info.end());
    
    int left = 0;
    int right = 0;
    int sum = 0;
    
    for (const auto& p : info) {
        if (p.first > right) {
            return false;
        }
        
        sum += p.second;
        right = max(right, p.first + p.second);
    }
    
    return sum == right;
}

int main() {
    int n, m;
    cin >> n >> m;
    
    vector<pair<int, int>> info(m);
    for (int i = 0; i < m; ++i) {
        cin >> info[i].first >> info[i].second >> info[i].third;
    }
    
    if (checkConsistency(info)) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
