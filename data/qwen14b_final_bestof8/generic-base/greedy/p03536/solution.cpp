#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<pair<int, int>> participants(N);
    for (auto &p : participants) {
        cin >> p.first >> p.second;
    }
    
    sort(participants.begin(), participants.end());
    
    long long stack_height = 0;
    int count = 0;
    
    for (const auto &p : participants) {
        if (stack_height <= p.first) {
            stack_height += p.second;
            ++count;
        }
    }
    
    cout << count << endl;
    return 0;
}
