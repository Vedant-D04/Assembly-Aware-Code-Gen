#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> A(n);
    for(int &x : A) cin >> x;

    int m;
    cin >> m;
    vector<int> B(m);
    for(int &x : B) cin >> x;

    int i = 0, j = 0;
    while(i < n){
        if(j == m || A[i] < B[j]){
            cout << A[i] << '\n';
            i++;
        } else if(A[i] == B[j]){
            i++;
            j++;
        } else {
            j++;
        }
    }

    return 0;
}
