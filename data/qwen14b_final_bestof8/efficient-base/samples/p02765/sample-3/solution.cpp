#include <iostream>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, R;
    cin >> N >> R;

    int inner_rating = R;
    if(N < 10){
        inner_rating += 100 * (10 - N);
    }

    cout << inner_rating << '\n';
    return 0;
}
