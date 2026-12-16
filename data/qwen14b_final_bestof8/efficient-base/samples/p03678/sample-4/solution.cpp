#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    string s;
    long long l, r;
    cin >> s >> l >> r;
    
    int n = s.size();
    if(n == 1){
        for(int i=0;i<26;++i){
            cout << (l<=1 && 1<=r ? 1 : 0) << (i==25 ? '\n' : ' ');
        }
        return 0;
    }
    
    // Check if s is already an even string
    bool is_even = true;
    for(int i=0;i<n/2;++i){
        if(s[i] != s[i+n/2]){
            is_even = false;
            break;
        }
    }
    
    if(is_even){
        string t = s + s;
        long long len = t.size();
        
        vector<long long> cnt(26);
        for(long long i=l-1;i<r;++i){
            cnt[t[i]-'a']++;
        }
        
        for(int i=0;i<26;++i){
            cout << cnt[i] << (i==25 ? '\n' : ' ');
        }
        return 0;
    }
    
    // If s is not even, compute the smallest even string
    string even_s = s + s;
    for(int i=n/2+1;i<n;++i){
        if(even_s[i] != s[i-n/2]){
            even_s[i] = s[i-n/2];
        }
    }
    
    // Now, even_s is the smallest even string that can be formed
    n = even_s.size();
    
    // Compute the periodicity of the even_s
    int period = n;
    for(int i=1;i<n/2;++i){
        if(even_s.substr(0, i) == even_s.substr(i, i)){
            period = i;
            break;
        }
    }
    
    // Compute the character counts in one period
    vector<long long> cnt(26);
    for(int i=0;i<period;++i){
        cnt[even_s[i]-'a']++;
    }
    
    // Compute the total count from l to r
    long long start_period = (l-1) / period;
    long long end_period = r / period;
    long long start_offset = (l-1) % period;
    long long end_offset = r % period;
    
    vector<long long> result(26);
    
    // Count for full periods
    for(int i=0;i<26;++i){
        result[i] += cnt[i] * (end_period - start_period);
    }
    
    // Count for the start partial period
    for(int i=start_offset;i<period;++i){
        result[even_s[i]-'a']++;
    }
    
    // Count for the end partial period
    for(int i=0;i<end_offset;++i){
        result[even_s[i]-'a']++;
    }
    
    // Output the result
    for(int i=0;i<26;++i){
        cout << result[i] << (i==25 ? '\n' : ' ');
    }
    
    return 0;
}
