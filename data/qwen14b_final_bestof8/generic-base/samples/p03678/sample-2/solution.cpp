#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    string S;
    ll l, r;
    cin >> S >> l >> r;

    int n = S.size();
    int half = n / 2;

    // Check if S is already the shortest even string
    bool is_even = true;
    for(int i = 0; i < half; ++i){
        if(S[i] != S[i + half]){
            is_even = false;
            break;
        }
    }

    if(!is_even){
        // Compute f(S)
        string T = S + S;
        for(int i = 0; i < half; ++i){
            if(T[i] != T[i + n]){
                T[i + n] = T[i];
            }
        }
        S = T;
    }

    // Now S is the shortest even string
    n = S.size();
    half = n / 2;

    // Count occurrences of each letter in the first half
    vector<int> count(26, 0);
    for(char c : S.substr(0, half)){
        count[c - 'a']++;
    }

    // Calculate the number of full repetitions in the range [l, r]
    ll start = (l - 1) / half;
    ll end = r / half;

    // Calculate the remaining part after full repetitions
    ll remaining_start = (l - 1) % half;
    ll remaining_end = r % half;

    // Initialize result array
    vector<ll> result(26, 0);

    // Add contributions from full repetitions
    for(int i = 0; i < 26; ++i){
        result[i] = (end - start) * count[i];
    }

    // Add contributions from the remaining part at the start
    for(ll i = remaining_start; i < min(remaining_end, (ll)half); ++i){
        result[S[i] - 'a']++;
    }

    // Add contributions from the remaining part at the end
    if(remaining_end > half){
        for(ll i = 0; i < remaining_end - half; ++i){
            result[S[i] - 'a']++;
        }
    }

    // Output the result
    for(int i = 0; i < 26; ++i){
        cout << result[i] << (i == 25 ? '\n' : ' ');
    }

    return 0;
}
