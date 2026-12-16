#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main(){
    int N, X;
    cin >> N >> X;
    vector<int> mi(N);
    for(int i=0; i<N; ++i){
        cin >> mi[i];
    }
    sort(mi.begin(), mi.end());
    int sum = 0;
    for(int i=0; i<N; ++i){
        sum += mi[i];
    }
    if(sum > X){
        cout << 0 << endl;
        return 0;
    }
    int remaining = X - sum;
    int result = N;
    for(int i=0; i<N; ++i){
        result += remaining / mi[i];
        remaining %= mi[i];
    }
    cout << result << endl;
}
