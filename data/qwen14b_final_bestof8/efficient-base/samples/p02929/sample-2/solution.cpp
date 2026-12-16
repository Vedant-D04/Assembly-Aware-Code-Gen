#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string S;
    cin >> S;

    // Count the number of black and white squares
    int black = 0;
    for(char c : S){
        if(c == 'B') ++black;
    }
    int white = 2 * N - black;

    // If the number of black squares is odd, it's impossible to make all squares white
    if(black % 2 != 0){
        cout << 0 << '\n';
        return 0;
    }

    // Calculate the number of ways to pair up the black squares
    // We need to pair up all black squares into N pairs
    // The number of ways to do this is the double factorial of (black / 2)
    // (black / 2)!! = (black / 2) * (black / 2 - 2) * ... * 2 * 1
    ll ways = 1;
    for(int i = black / 2; i >= 1; --i){
        ways = (ways * i) % MOD;
    }

    // Since we can choose any white square to pair with any black square,
    // and there are white black pairs, the total number of ways is
    // ways * (white choose black / 2)
    // This is equivalent to ways * (white! / ((black / 2)! * (white - black / 2)!))

    // However, since we are only interested in the number of ways modulo MOD,
    // we can use Fermat's little theorem to compute the modular inverse
    // (a / b) % MOD = (a * modInverse(b)) % MOD
    // modInverse(b) = b^(MOD-2) % MOD

    // Precompute factorials and their modular inverses
    vector<ll> fact(white + 1, 1);
    vector<ll> invfact(white + 1, 1);
    for(int i = 2; i <= white; ++i){
        fact[i] = (fact[i - 1] * i) % MOD;
        invfact[i] = modInverse(fact[i], MOD);
    }

    // Compute (white! / ((black / 2)! * (white - black / 2)!)) % MOD
    ll comb = (fact[white] * invfact[black / 2]) % MOD;
    comb = (comb * invfact[white - black / 2]) % MOD;

    // Final result is (ways * comb) % MOD
    ll result = (ways * comb) % MOD;

    cout << result << '\n';
    return 0;
}
