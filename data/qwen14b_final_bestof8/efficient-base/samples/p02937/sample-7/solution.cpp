#include <iostream>
#include <string>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s, t;
    cin >> s >> t;
    long long n = s.size(), m = t.size();
    long long cnt = 0, pos = 0;
    bool found = false;
    while(cnt * n < m){
        if(pos >= n){
            cnt++;
            pos = 0;
        }
        if(s[pos] == t[cnt * n + pos]){
            cnt++;
            pos = 0;
        } else {
            pos++;
        }
        if(cnt * n >= m){
            found = true;
            break;
        }
    }
    if(found){
        cout << cnt * n / m * n + pos + 1;
    } else {
        cout << -1;
    }
    cout << '\n';
    return 0;
}
