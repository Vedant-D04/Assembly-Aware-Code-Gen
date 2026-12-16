#include<iostream>
using namespace std;

int main(){
    long long L, n, i, j, st, dr, rez = 0, A[200005], S[200005];
    ios::sync_with_stdio(false);
    cin >> L >> n;
    for(i = 1; i <= n; ++i){
        cin >> A[i];
        S[i] = S[i-1] + A[i];
    }

    // Calculate the maximum distance for the original direction
    for(i = 1; i <= n; ++i){
        j = i-1;
        if(j >= n-j) dr = j; else dr = n-j;
        rez = max(rez, 2LL*(S[i-1]-S[i-dr-1]) + 2LL*(dr*L-(S[i+dr]-S[i])) + L-A[i]);
    }

    // Reflect the coordinates
    for(i = 1; i <= n; ++i){
        A[i] = L - A[i];
    }

    // Reverse the reflected coordinates
    for(i = 1; i <= n/2; ++i){
        swap(A[i], A[n-i+1]);
    }

    // Recalculate the prefix sums for the reflected coordinates
    S[0] = 0;
    for(i = 1; i <= n; ++i){
        S[i] = S[i-1] + A[i];
    }

    // Calculate the maximum distance for the reflected direction
    for(i = 1; i <= n; ++i){
        j = i-1;
        if(j >= n-j) dr = j; else dr = n-j;
        rez = max(rez, 2LL*(S[i-1]-S[i-dr-1]) + 2LL*(dr*L-(S[i+dr]-S[i])) + L-A[i]);
    }

    cout << rez << "\n";
    return 0;
}
