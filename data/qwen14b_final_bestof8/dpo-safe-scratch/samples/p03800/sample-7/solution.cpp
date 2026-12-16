#include <bits/stdc++.h>
using namespace std;

int main(){
    int n;
    cin >> n;
    string s;
    cin >> s;
    
    // Initialize the answer array with -1
    vector<char> ans(n, -1);
    
    // Try to assign species starting from the first animal
    for(char start_species: {'S', 'W'}){
        // Initialize the answer array with the chosen starting species
        for(int i = 0; i < n; ++i)
            ans[i] = (start_species + i) % 2 == 0 ? 'S' : 'W';
        
        bool valid = true;
        // Check consistency of the assigned species with the responses
        for(int i = 0; i < n && valid; ++i){
            char left = ans[(i - 1 + n) % n];
            char right = ans[(i + 1) % n];
            char response = s[i];
            bool same_species = left == right;
            if((response == 'o' && !same_species) || (response == 'x' && same_species)){
                valid = false;
            }
        }
        // If a valid assignment is found, print it and return
        if(valid){
            for(char c: ans)
                cout << c;
            cout << endl;
            return 0;
        }
    }
    // If no valid assignment is found, print -1
    cout << "-1" << endl;
}
