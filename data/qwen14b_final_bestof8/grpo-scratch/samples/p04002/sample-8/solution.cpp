#include <iostream>
#include <vector>
#include <set>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll H, W, N;
    cin >> H >> W >> N;

    vector<ll> a(N), b(N);
    for(int i=0;i<N;i++){
        cin >> a[i] >> b[i];
    }

    // Sort and remove duplicates
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    b.erase(unique(b.begin(), b.end()), b.end());

    int n = a.size();
    int m = b.size();

    // Count the frequency of each element in a and b
    vector<int> fa(n+1, 0);
    vector<int> fb(m+1, 0);
    for(int i=0;i<n;i++) fa[a[i]]++;
    for(int i=0;i<m;i++) fb[b[i]]++;

    // Calculate prefix sums
    vector<int> psa(n+1, 0);
    vector<int> psb(m+1, 0);
    for(int i=1;i<=n;i++) psa[i] = psa[i-1] + fa[i];
    for(int i=1;i<=m;i++) psb[i] = psb[i-1] + fb[i];

    // Count the number of 3x3 subrectangles containing exactly j black cells
    vector<ll> ans(10, 0);
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            if(i+2 > n || j+2 > m) continue;
            int black_cells = fa[a[i-1]] + fa[a[i]] + fa[a[i+1]] + fb[b[j-1]] + fb[b[j]] + fb[b[j+1]] - 3;
            ans[black_cells]++;
        }
    }

    // Output the results
    for(int j=0;j<10;j++){
        cout << ans[j] << "\n";
    }

    return 0;
}
