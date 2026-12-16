#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

typedef long long ll;

const int MAXN = 100005;
int arr[MAXN];
ll tree[MAXN * 4];

void update(int node, int start, int end, int idx, int val) {
    if (start == end) {
        tree[node] = val;
        return;
    }
    int mid = (start + end) / 2;
    if (idx <= mid)
        update(2 * node, start, mid, idx, val);
    else
        update(2 * node + 1, mid + 1, end, idx, val);
    tree[node] = min(tree[2 * node], tree[2 * node + 1]);
}

ll query(int node, int start, int end, int l, int r) {
    if (r < start || end < l)
        return 1e9 + 1;
    if (l <= start && end <= r)
        return tree[node];
    int mid = (start + end) / 2;
    return min(query(2 * node, start, mid, l, r), query(2 * node + 1, mid + 1, end, l, r));
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    for(int i = 1; i <= N; ++i){
        cin >> arr[i];
    }
    
    vector<ll> medians;
    for(int l = 1; l <= N; ++l){
        ll current_min = 1e9 + 1;
        for(int r = l; r <= N; ++r){
            current_min = min(current_min, (ll)arr[r]);
            update(1, 1, N, r, current_min);
            ll med = query(1, 1, N, l, r);
            medians.push_back(med);
        }
    }
    
    nth_element(medians.begin(), medians.begin() + medians.size() / 2, medians.end());
    cout << medians[medians.size() / 2] << '\n';
    
    return 0;
}
