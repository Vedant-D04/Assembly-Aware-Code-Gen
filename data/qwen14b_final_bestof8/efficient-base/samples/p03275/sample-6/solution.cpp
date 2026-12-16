#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 100005;

int a[MAXN];
int m[MAXN * MAXN];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    for(int i = 0; i < N; ++i){
        cin >> a[i];
    }

    int idx = 0;
    for(int l = 0; l < N; ++l){
        vector<int> subseq;
        for(int r = l; r < N; ++r){
            subseq.push_back(a[r]);
            sort(subseq.begin(), subseq.end());
            m[idx++] = subseq[subseq.size() / 2];
        }
    }

    nth_element(m, m + idx / 2, m + idx);
    cout << m[idx / 2] << '\n';

    return 0;
}
