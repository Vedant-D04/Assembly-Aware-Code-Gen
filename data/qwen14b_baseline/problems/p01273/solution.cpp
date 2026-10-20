#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    while (cin >> N >> M) {
        if (N == 0 && M == 0) break;
        
        vector<pair<int, pair<int, int>>> packets(M);
        for (int i = 0; i < M; ++i) {
            cin >> packets[i].first >> packets[i].second.first >> packets[i].second.second;
        }
        
        sort(packets.begin(), packets.end());
        
        unordered_map<int, bool> infected;
        infected[1] = true;
        
        for (const auto& packet : packets) {
            int t = packet.first;
            int s = packet.second.first;
            int d = packet.second.second;
            
            if (infected[s]) {
                infected[d] = true;
            }
        }
        
        int count = 0;
        for (const auto& p : infected) {
            ++count;
        }
        
        cout << count << endl;
    }
    
    return 0;
}
