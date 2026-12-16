#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 18;
const int MAXM = (1 << MAXN);

int N;
string S;
ll dp[MAXM][MAXM];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    cin >> N >> S;
    
    int len = 2 * N;
    
    // Initialize dp array
    for(int i = 0; i < MAXM; i++){
        for(int j = 0; j < MAXM; j++){
            dp[i][j] = 0;
        }
    }
    
    // Base case: when no characters are chosen
    dp[0][0] = 1;
    
    // Fill the dp table
    for(int i = 0; i < len; i++){
        for(int j = 0; j < MAXM; j++){
            for(int k = 0; k < MAXM; k++){
                if((j & (1 << i)) == 0 && (k & (1 << (len - i - 1))) == 0){
                    dp[j | (1 << i)][k | (1 << (len - i - 1))] += dp[j][k];
                }
            }
        }
    }
    
    // Calculate the result
    ll result = 0;
    for(int i = 0; i < MAXM; i++){
        for(int j = 0; j < MAXM; j++){
            if(dp[i][j] > 0){
                string red = "";
                string blue = "";
                for(int k = 0; k < len; k++){
                    if(i & (1 << k)){
                        red += S[k];
                    }
                    if(j & (1 << k)){
                        blue += S[k];
                    }
                }
                reverse(blue.begin(), blue.end());
                if(red == blue){
                    result += dp[i][j];
                }
            }
        }
    }
    
    cout << result << "\n";
    
    return 0;
}
