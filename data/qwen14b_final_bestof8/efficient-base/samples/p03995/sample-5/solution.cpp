#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll R, C, N;
    cin >> R >> C >> N;

    vector<ll> top_left(R * C, -1);
    vector<ll> top_right(R * C, -1);
    vector<ll> bottom_left(R * C, -1);
    vector<ll> bottom_right(R * C, -1);

    auto get_index = [&](ll r, ll c) { return (r - 1) * C + (c - 1); };

    for (ll i = 0; i < N; ++i) {
        ll r, c, a;
        cin >> r >> c >> a;
        ll idx = get_index(r, c);
        if (r > 1 && c > 1) {
            ll tl_idx = get_index(r - 1, c - 1);
            ll br_idx = get_index(r, c);
            ll tr_idx = get_index(r - 1, c);
            ll bl_idx = get_index(r, c - 1);
            if (top_left[tl_idx] == -1) {
                top_left[tl_idx] = a;
            } else if (top_left[tl_idx] != a) {
                cout << "No\n";
                return 0;
            }
            if (bottom_right[br_idx] == -1) {
                bottom_right[br_idx] = a;
            } else if (bottom_right[br_idx] != a) {
                cout << "No\n";
                return 0;
            }
            if (top_right[tr_idx] == -1) {
                top_right[tr_idx] = a;
            } else if (top_right[tr_idx] != a) {
                cout << "No\n";
                return 0;
            }
            if (bottom_left[bl_idx] == -1) {
                bottom_left[bl_idx] = a;
            } else if (bottom_left[bl_idx] != a) {
                cout << "No\n";
                return 0;
            }
        } else if (r > 1) {
            ll tl_idx = get_index(r - 1, c);
            ll br_idx = get_index(r, c);
            if (top_left[tl_idx] == -1) {
                top_left[tl_idx] = a;
            } else if (top_left[tl_idx] != a) {
                cout << "No\n";
                return 0;
            }
            if (bottom_right[br_idx] == -1) {
                bottom_right[br_idx] = a;
            } else if (bottom_right[br_idx] != a) {
                cout << "No\n";
                return 0;
            }
        } else if (c > 1) {
            ll tl_idx = get_index(r, c - 1);
            ll br_idx = get_index(r, c);
            if (top_left[tl_idx] == -1) {
                top_left[tl_idx] = a;
            } else if (top_left[tl_idx] != a) {
                cout << "No\n";
                return 0;
            }
            if (bottom_right[br_idx] == -1) {
                bottom_right[br_idx] = a;
            } else if (bottom_right[br_idx] != a) {
                cout << "No\n";
                return 0;
            }
        }
    }

    for (ll r = 1; r <= R; ++r) {
        for (ll c = 1; c <= C; ++c) {
            ll idx = get_index(r, c);
            if (r > 1 && c > 1) {
                ll tl_idx = get_index(r - 1, c - 1);
                ll br_idx = get_index(r, c);
                ll tr_idx = get_index(r - 1, c);
                ll bl_idx = get_index(r, c - 1);
                if (top_left[tl_idx] == -1) {
                    top_left[tl_idx] = bottom_right[br_idx];
                } else if (top_left[tl_idx] != bottom_right[br_idx]) {
                    cout << "No\n";
                    return 0;
                }
                if (bottom_right[br_idx] == -1) {
                    bottom_right[br_idx] = top_left[tl_idx];
                } else if (bottom_right[br_idx] != top_left[tl_idx]) {
                    cout << "No\n";
                    return 0;
                }
                if (top_right[tr_idx] == -1) {
                    top_right[tr_idx] = bottom_left[bl_idx];
                } else if (top_right[tr_idx] != bottom_left[bl_idx]) {
                    cout << "No\n";
                    return 0;
                }
                if (bottom_left[bl_idx] == -1) {
                    bottom_left[bl_idx] = top_right[tr_idx];
                } else if (bottom_left[bl_idx] != top_right[tr_idx]) {
                    cout << "No\n";
                    return 0;
                }
            } else if (r > 1) {
                ll tl_idx = get_index(r - 1, c);
                ll br_idx = get_index(r, c);
                if (top_left[tl_idx] == -1) {
                    top_left[tl_idx] = bottom_right[br_idx];
                } else if (top_left[tl_idx] != bottom_right[br_idx]) {
                    cout << "No\n";
                    return 0;
                }
                if (bottom_right[br_idx] == -1) {
                    bottom_right[br_idx] = top_left[tl_idx];
                } else if (bottom_right[br_idx] != top_left[tl_idx]) {
                    cout << "No\n";
                    return 0;
                }
            } else if (c > 1) {
                ll tl_idx = get_index(r, c - 1);
                ll br_idx = get_index(r, c);
                if (top_left[tl_idx] == -1) {
                    top_left[tl_idx] = bottom_right[br_idx];
                } else if (top_left[tl_idx] != bottom_right[br_idx]) {
                    cout << "No\n";
                    return 0;
                }
                if (bottom_right[br_idx] == -1) {
                    bottom_right[br_idx] = top_left[tl_idx];
                } else if (bottom_right[br_idx] != top_left[tl_idx]) {
                    cout << "No\n";
                    return 0;
                }
            }
        }
    }

    cout << "Yes\n";
    return 0;
}
