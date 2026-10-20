#include <iostream>
#include <vector>
using namespace std;

typedef long long ll;

ll dp[51][51][51];

int main(){
    int N, A;
    cin >> N >> A;
    vector<int> x(N);
    for(int i=0;i<N;i++) cin >> x[i];
    
    // Initialize dp array
    for(int i=0;i<=N;i++){
        for(int j=0;j<=N;j++){
            for(int k=0;k<=50*N;k++){
                dp[i][j][k] = 0;
            }
        }
    }
    
    // Base case: There's one way to have sum 0 with 0 cards
    dp[0][0][0] = 1;
    
    // Fill the dp table
    for(int i=1;i<=N;i++){
        for(int j=0;j<=N;j++){
            for(int k=0;k<=50*N;k++){
                dp[i][j][k] = dp[i-1][j][k]; // Not taking the i-th card
                if(j > 0 && k >= x[i-1]){
                    dp[i][j][k] += dp[i-1][j-1][k-x[i-1]]; // Taking the i-th card
                }
            }
        }
    }
    
    // Calculate the result
    ll result = 0;
    for(int j=1;j<=N;j++){
        result += dp[N][j][j*A];
    }
    
    cout << result << endl;
    
    return 0;
}
