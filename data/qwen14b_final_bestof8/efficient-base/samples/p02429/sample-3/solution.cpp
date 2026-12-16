#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> T(k);
    for(auto &x : T) cin >> x;

    int N = 1 << k;
    for(int i = 0; i < N; ++i){
        int subset = 0;
        vector<int> elements;
        for(int j = 0; j < k; ++j){
            if(i & (1 << j)){
                subset |= (1 << T[j]);
                elements.push_back(T[j]);
            }
        }
        cout << subset << ":";
        for(size_t j = 0; j < elements.size(); ++j){
            if(j > 0) cout << ' ';
            cout << elements[j];
        }
        cout << '\n';
    }

    return 0;
}
