#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool checkConsistency(const vector<pair<int, int>>& info) {
    sort(info.begin(), info.end());
    
    for (int i = 1; i < info.size(); ++i) {
        if (info[i].first <= info[i-1].second) {
            return false;
        }
    }
    
    return true;
}

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<pair<int, int>> info(M);
    for (int i = 0; i < M; ++i) {
        cin >> info[i].first >> info[i].second >> info[i].third;
    }
    
    if (checkConsistency(info)) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
