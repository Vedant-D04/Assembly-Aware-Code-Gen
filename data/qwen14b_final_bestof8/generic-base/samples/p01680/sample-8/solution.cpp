#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

int find_set(int x, vector<int>& parent) {
    return parent[x] == x ? x : parent[x] = find_set(parent[x], parent);
}

void union_sets(int a, int b, vector<int>& parent) {
    a = find_set(a, parent);
    b = find_set(b, parent);
    if (a != b) {
        parent[b] = a;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int N, M;
        cin >> N >> M;
        if (N == 0 && M == 0) break;

        vector<int> parent(N + 1);
        for (int i = 1; i <= N; ++i) {
            parent[i] = i;
        }

        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            union_sets(a, b, parent);
        }

        unordered_set<int> unique_roots;
        for (int i = 1; i <= N; ++i) {
            unique_roots.insert(find_set(i, parent));
        }

        long long result = 1;
        for (int root : unique_roots) {
            int count = 0;
            for (int i = 1; i <= N; ++i) {
                if (find_set(i, parent) == root) {
                    ++count;
                }
            }
            result = (result * (1LL << count)) % MOD;
        }

        cout << result << '\n';
    }

    return 0;
}
