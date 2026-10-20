#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    int M;
    cin >> M;
    
    vector<pair<int, int>> digits(M);
    for (int i = 0; i < M; ++i) {
        cin >> digits[i].first >> digits[i].second;
    }
    
    long long totalDigits = 0;
    for (const auto& d : digits) {
        totalDigits += d.second;
    }
    
    if (totalDigits <= 9) {
        cout << 0 << endl;
        return 0;
    }
    
    int maxRounds = 0;
    while (totalDigits > 9) {
        int newDigits = 0;
        for (int i = 0; i < M; ++i) {
            if (digits[i].second > 0) {
                newDigits += digits[i].second - 1;
                if (i > 0 && digits[i].first + digits[i-1].first <= 9) {
                    newDigits++;
                }
            }
        }
        totalDigits = newDigits;
        maxRounds++;
    }
    
    cout << maxRounds << endl;
    return 0;
}
