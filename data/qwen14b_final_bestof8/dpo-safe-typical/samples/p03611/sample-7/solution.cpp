#include <iostream>
#include <vector>
#include <algorithm>

int main(){
    int N;
    std::cin >> N;
    std::vector<int> vec(N);
    for(auto &v : vec){
        std::cin >> v;
    }
    std::sort(vec.begin(), vec.end());
    
    int best = 0;
    for(int i = 0; i < N; ++i){
        int same = 0;
        for(int j = i + 1; j < N && vec[j] == vec[i]; ++j, ++same){}
        int left = i ? vec[i] - vec[i-1] - 1 : vec[i];
        int right = (i+same < N-1) ? vec[i+same+1] - vec[i+same] - 1 : vec[N-1] - vec[i+same];
        best = std::max(best, same + 1 + std::min(left, right));
        i += same;
    }
    std::cout << best;
}
