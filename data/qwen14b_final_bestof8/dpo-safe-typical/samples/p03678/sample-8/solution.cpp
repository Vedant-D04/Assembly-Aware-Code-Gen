#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <cstdint>

using namespace std;

typedef int64_t llint;
typedef uint64_t ullint;

const int ALPHABET_SIZE = 26;

struct Alphs {
    array<int, ALPHABET_SIZE> counts;
    Alphs() { counts.fill(0); }
    void add(const Alphs& other) {
        for (int i = 0; i < ALPHABET_SIZE; ++i) {
            counts[i] += other.counts[i];
        }
    }
    void subtract(const Alphs& other) {
        for (int i = 0; i < ALPHABET_SIZE; ++i) {
            counts[i] -= other.counts[i];
        }
    }
};

vector<llint> retu;
vector<Alphs> mowa;
string str;

void retus() {
    llint k = retu.back();
    Alphs a = mowa.back();
    while (true) {
        k += retu[retu.size() - 2]; retu.push_back(k);
        a.add(mowa[mowa.size() - 2]); mowa.push_back(a);
        if (retu.back() > 2e18) return;
    }
}

Alphs solve(llint x, llint fu) {
    Alphs ans;
    if (fu == 0 || fu == 1) {
        for (llint i = 0; i < x; ++i) {
            ans.counts[str[i] - 'a']++;
        }
        return ans;
    }
    if (x < retu[fu - 1]) return solve(x, fu - 1);
    ans = mowa[fu - 1];
    ans.add(solve(x - retu[fu - 1], fu - 2));
    return ans;
}

int main() {
    llint l, r;
    cin >> str >> l >> r;
    llint n = str.size();
    n /= 2;
    
    Alphs it;
    for (llint i = 0; i < n; ++i) {
        it.counts[str[i] - 'a']++;
    }
    mowa.push_back(it);
    retu.push_back(n);
    
    for (llint i = 0; i < n; ++i) {
        str.pop_back();
    }
    
    llint half_len = n;
    for (llint i = 1; i < n; ++i) {
        if (equal(str.begin(), str.begin() + i, str.rbegin())) {
            half_len = i;
            break;
        }
    }
    
    for (llint i = 0; i < n - half_len; ++i) {
        str.push_back(str[i]);
        it.counts[str[i] - 'a']++;
    }
    mowa.push_back(it);
    retu.push_back(str.size());
    
    retus();
    
    auto ans = solve(r, retu.size());
    auto start = solve(l - 1, retu.size());
    ans.subtract(start);
    
    for (int i = 0; i < ALPHABET_SIZE; ++i) {
        cout << ans.counts[i] << " ";
    }
    cout << endl;
    
    return 0;
}
