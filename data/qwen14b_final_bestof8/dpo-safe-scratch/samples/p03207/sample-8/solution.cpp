#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    vector<int> prices(N);
    for(auto &p:prices){
        cin >> p;
    }
    sort(prices.begin(), prices.end(), greater<int>());
    prices[0] /= 2;
    int sum = accumulate(prices.begin(), prices.end(), 0);
    cout << sum << "\n";
}
