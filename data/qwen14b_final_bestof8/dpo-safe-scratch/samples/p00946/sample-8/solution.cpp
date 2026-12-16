#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, m;
    cin >> n >> m;
    
    vector<int> sequence(n);
    unordered_map<int, int> position;
    
    for(int i = 0; i < n; ++i){
        sequence[i] = i + 1;
        position[sequence[i]] = i;
    }
    
    while(m--){
        int request;
        cin >> request;
        
        if(position.count(request)){
            int pos = position[request];
            
            // Move the element to the front
            int temp = sequence[pos];
            for(int j = pos; j > 0; --j){
                sequence[j] = sequence[j - 1];
                position[sequence[j]] = j;
            }
            sequence[0] = temp;
            position[temp] = 0;
        }
    }
    
    for(int i = 0; i < n; ++i){
        cout << sequence[i] << "\n";
    }
    
    return 0;
}
