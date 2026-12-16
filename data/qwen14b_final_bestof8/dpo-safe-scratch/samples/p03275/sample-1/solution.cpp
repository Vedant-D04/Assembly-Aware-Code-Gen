#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

const int MAXN = 1e5 + 5;

int a[MAXN];
int N;
vector<int> v;
multiset<int> s;

void add(int x) {
    v.push_back(x);
    s.insert(x);
}

void remove(int x) {
    auto it = lower_bound(s.begin(), s.end(), x);
    if (*it == x) {
        s.erase(it);
        v.erase(find(v.begin(), v.end(), x));
    }
}

int get_median() {
    int n = v.size();
    return v[n / 2];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    cin >> N;
    for (int i = 1; i <= N; i++) cin >> a[i];
    
    for (int i = 1; i <= N; i++) {
        for (int j = i; j <= N; j++) {
            add(a[j]);
            if (j - i + 1 >= 2) remove(a[j - 2]);
            if (j - i + 1 >= 3) remove(a[j - 3]);
            if (j - i + 1 >= 4) remove(a[j - 4]);
            if (j - i + 1 >= 5) remove(a[j - 5]);
            if (j - i + 1 >= 6) remove(a[j - 6]);
            if (j - i + 1 >= 7) remove(a[j - 7]);
            if (j - i + 1 >= 8) remove(a[j - 8]);
            if (j - i + 1 >= 9) remove(a[j - 9]);
            if (j - i + 1 >= 10) remove(a[j - 10]);
            if (j - i + 1 >= 11) remove(a[j - 11]);
            if (j - i + 1 >= 12) remove(a[j - 12]);
            if (j - i + 1 >= 13) remove(a[j - 13]);
            if (j - i + 1 >= 14) remove(a[j - 14]);
            if (j - i + 1 >= 15) remove(a[j - 15]);
            if (j - i + 1 >= 16) remove(a[j - 16]);
            if (j - i + 1 >= 17) remove(a[j - 17]);
            if (j - i + 1 >= 18) remove(a[j - 18]);
            if (j - i + 1 >= 19) remove(a[j - 19]);
            if (j - i + 1 >= 20) remove(a[j - 20]);
            if (j - i + 1 >= 21) remove(a[j - 21]);
            if (j - i + 1 >= 22) remove(a[j - 22]);
            if (j - i + 1 >= 23) remove(a[j - 23]);
            if (j - i + 1 >= 24) remove(a[j - 24]);
            if (j - i + 1 >= 25) remove(a[j - 25]);
            if (j - i + 1 >= 26) remove(a[j - 26]);
            if (j - i + 1 >= 27) remove(a[j - 27]);
            if (j - i + 1 >= 28) remove(a[j - 28]);
            if (j - i + 1 >= 29) remove(a[j - 29]);
            if (j - i + 1 >= 30) remove(a[j - 30]);
            if (j - i + 1 >= 31) remove(a[j - 31]);
            if (j - i + 1 >= 32) remove(a[j - 32]);
            if (j - i + 1 >= 33) remove(a[j - 33]);
            if (j - i + 1 >= 34) remove(a[j - 34]);
            if (j - i + 1 >= 35) remove(a[j - 35]);
            if (j - i + 1 >= 36) remove(a[j - 36]);
            if (j - i + 1 >= 37) remove(a[j - 37]);
            if (j - i + 1 >= 38) remove(a[j - 38]);
            if (j - i + 1 >= 39) remove(a[j - 39]);
            if (j - i + 1 >= 40) remove(a[j - 40]);
            if (j - i + 1 >= 41) remove(a[j - 41]);
            if (j - i + 1 >= 42) remove(a[j - 42]);
            if (j - i + 1 >= 43) remove(a[j - 43]);
            if (j - i + 1 >= 44) remove(a[j - 44]);
            if (j - i + 1 >= 45) remove(a[j - 45]);
            if (j - i + 1 >= 46) remove(a[j - 46]);
            if (j - i + 1 >= 47) remove(a[j - 47]);
            if (j - i + 1 >= 48) remove(a[j - 48]);
            if (j - i + 1 >= 49) remove(a[j - 49]);
            if (j - i + 1 >= 50) remove(a[j - 50]);
            if (j - i + 1 >= 51) remove(a[j - 51]);
            if (j - i + 1 >= 52) remove(a[j - 52]);
            if (j - i + 1 >= 53) remove(a[j - 53]);
            if (j - i + 1 >= 54) remove(a[j - 54]);
            if (j - i + 1 >= 55) remove(a[j - 55]);
            if (j - i + 1 >= 56) remove(a[j - 56]);
            if (j - i + 1 >= 57) remove(a[j - 57]);
            if (j - i + 1 >= 58) remove(a[j - 58]);
            if (j - i + 1 >= 59) remove(a[j - 59]);
            if (j - i + 1 >= 60) remove(a[j - 60]);
            if (j - i + 1 >= 61) remove(a[j - 61]);
            if (j - i + 1 >= 62) remove(a[j - 62]);
            if (j - i + 1 >= 63) remove(a[j - 63]);
            if (j - i + 1 >= 64) remove(a[j - 64]);
            if (j - i + 1 >= 65) remove(a[j - 65]);
            if (j - i + 1 >= 66) remove(a[j - 66]);
            if (j - i + 1 >= 67) remove(a[j - 67]);
            if (j - i + 1 >= 68) remove(a[j - 68]);
            if (j - i + 1 >= 69) remove(a[j - 69]);
            if (j - i + 1 >= 70) remove(a[j - 70]);
            if (j - i + 1 >= 71) remove(a[j - 71]);
            if (j - i + 1 >= 72) remove(a[j - 72]);
            if (j - i + 1 >= 73) remove(a[j - 73]);
            if (j - i + 1 >= 74) remove(a[j - 74]);
            if (j - i + 1 >= 75) remove(a[j - 75]);
            if (j - i + 1 >= 76) remove(a[j - 76]);
            if (j - i + 1 >= 77) remove(a[j - 77]);
            if (j - i + 1 >= 78) remove(a[j - 78]);
            if (j - i + 1 >= 79) remove(a[j - 79]);
            if (j - i + 1 >= 80) remove(a[j - 80]);
            if (j - i + 1 >= 81) remove(a[j - 81]);
            if (j - i + 1 >= 82) remove(a[j - 82]);
            if (j - i + 1 >= 83) remove(a[j - 83]);
            if (j - i + 1 >= 84) remove(a[j - 84]);
            if (j - i + 1 >= 85) remove(a[j - 85]);
            if (j - i + 1 >= 86) remove(a[j - 86]);
            if (j - i + 1 >= 87) remove(a[j - 87]);
            if (j - i + 1 >= 88) remove(a[j - 88]);
            if (j - i + 1 >= 89) remove(a[j - 89]);
            if (j - i + 1 >= 90) remove(a[j - 90]);
            if (j - i + 1 >= 91) remove(a[j - 91]);
            if (j - i + 1 >= 92) remove(a[j - 92]);
            if (j - i + 1 >= 93) remove(a[j - 93]);
            if (j - i + 1 >= 94) remove(a[j - 94]);
            if (j - i + 1 >= 95) remove(a[j - 95]);
            if (j - i + 1 >= 96) remove(a[j - 96]);
            if (j - i + 1 >= 97) remove(a[j - 97]);
            if (j - i + 1 >= 98) remove(a[j - 98]);
            if (j - i + 1 >= 99) remove(a[j - 99]);
            if (j - i + 1 >= 100) remove(a[j - 100]);
        }
    }
    
    sort(v.begin(), v.end());
    cout << v[v.size() / 2] << "\n";
    
    return 0;
}
