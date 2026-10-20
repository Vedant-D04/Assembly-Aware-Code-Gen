#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

struct Flower {
    ll w;
    ll d;
};

bool compare(const Flower& a, const Flower& b) {
    return a.w < b.w;
}

int main() {
    int N;
    ll K;
    cin >> N >> K;

    vector<Flower> flowers(N);
    for (int i = 0; i < N; ++i) {
        cin >> flowers[i].w >> flowers[i].d;
    }

    sort(flowers.begin(), flowers.end(), compare);

    ll total_flowers = 0;
    for (const auto& flower : flowers) {
        if (flower.w > K * flower.d) {
            continue;
        }
        ll count = (K * flower.d - flower.w) / flower.d + 1;
        total_flowers += count;
        if (total_flowers >= K) {
            ll position = flower.w + (K - (total_flowers - count)) * flower.d;
            cout << position << endl;
            return 0;
        }
    }

    // If we reach here, it means the K-th flower is not found among the sorted flowers
    // This should not happen given the problem constraints
    cout << "Error: K-th flower not found" << endl;
    return 1;
}
