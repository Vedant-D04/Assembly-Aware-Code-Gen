#include <iostream>
#include <vector>
#include <unordered_map>
#include <cmath>

using namespace std;

bool isCubic(long long x) {
    long long root = round(pow(x, 1.0/3.0));
    return root * root * root == x;
}

int main() {
    int N;
    cin >> N;
    vector<long long> s(N);
    unordered_map<long long, int> countMap;

    for (int i = 0; i < N; ++i) {
        cin >> s[i];
        countMap[s[i]]++;
    }

    vector<pair<long long, int>> uniqueElements(countMap.begin(), countMap.end());

    int maxCircle = 0;
    for (const auto& [num, count] : uniqueElements) {
        bool canCircle = true;
        for (const auto& [otherNum, otherCount] : uniqueElements) {
            if (num != otherNum && isCubic(num * otherNum)) {
                canCircle = false;
                break;
            }
        }
        if (canCircle) {
            maxCircle += count;
        }
    }

    cout << maxCircle << endl;
    return 0;
}
