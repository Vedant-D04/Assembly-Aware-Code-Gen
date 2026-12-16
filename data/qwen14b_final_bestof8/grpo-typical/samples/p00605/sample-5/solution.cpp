#include <iostream>

using namespace std;

inline void readVector(int* arr, int size) {
    for(int i = 0; i < size; ++i) {
        cin >> arr[i];
    }
}

inline void subtractVectors(int* result, const int* toSubtract, int size) {
    for(int i = 0; i < size; ++i) {
        result[i] -= toSubtract[i];
    }
}

int main() {
    constexpr int MAX_K = 100;
    int fridge[MAX_K], blood[MAX_K];

    while(true) {
        int N, K;
        cin >> N >> K;
        if(N == 0 && K == 0) break;

        readVector(fridge, K);

        bool canPrepare = true;
        for(int i = 0; i < N; ++i) {
            readVector(blood, K);
            subtractVectors(fridge, blood, K);
        }

        for(int i = 0; i < K; ++i) {
            if(fridge[i] < 0) {
                canPrepare = false;
                break;
            }
        }

        cout << (canPrepare ? "Yes" : "No") << '\n';
    }

    return 0;
}
