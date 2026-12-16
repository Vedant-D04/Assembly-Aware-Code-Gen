#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n;
    vector<int> A(n);
    for(int &x : A) cin >> x;
    cin >> m;
    vector<int> B(m);
    for(int &x : B) cin >> x;

    int i = 0, j = 0;
    while(i < n && j < m){
        if(A[i] < B[j]){
            cout << A[i] << '\n';
            ++i;
        } else if(A[i] > B[j]){
            ++j;
        } else {
            ++i;
            ++j;
        }
    }

    while(i < n){
        cout << A[i] << '\n';
        ++i;
    }

    return 0;
}
