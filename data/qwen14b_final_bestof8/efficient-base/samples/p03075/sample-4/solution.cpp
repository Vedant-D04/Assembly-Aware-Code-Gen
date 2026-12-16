#include <iostream>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int a, b, c, d, e, k;
    cin >> a >> b >> c >> d >> e >> k;

    if((b-a > k) || (c-a > k) || (d-a > k) || (e-a > k) ||
       (c-b > k) || (d-b > k) || (e-b > k) ||
       (d-c > k) || (e-c > k) ||
       (e-d > k)){
        cout << ":(";
    } else {
        cout << "Yay!";
    }
    cout << '\n';
    return 0;
}
