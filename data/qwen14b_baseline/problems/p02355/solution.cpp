#include <iostream>
#include <vector>
#include <unordered_map>
#include <climits>

using namespace std;

int smallestWindow(vector<int>& arr, int N, int K) {
    unordered_map<int, int> countMap;
    int required = K;
    int formed = 0;
    int left = 0, right = 0;
    int ans = INT_MAX;

    while (right < N) {
        int element = arr[right];
        if (countMap[element] == 0) {
            formed++;
        }
        countMap[element]++;
        right++;

        while (left <= right && formed == required) {
            element = arr[left];
            if (ans > right - left) {
                ans = right - left;
            }
            countMap[element]--;
            if (countMap[element] == 0) {
                formed--;
            }
            left++;
        }
    }

    return (ans == INT_MAX) ? 0 : ans;
}

int main() {
    int N, K;
    cin >> N >> K;
    vector<int> arr(N);
    for (int i = 0; i < N; ++i) {
        cin >> arr[i];
    }

    cout << smallestWindow(arr, N, K) << endl;

    return 0;
}
