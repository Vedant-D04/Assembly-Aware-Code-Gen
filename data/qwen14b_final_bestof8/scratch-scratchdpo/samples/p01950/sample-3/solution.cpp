#include <stdio.h>
#include <vector>
#include <unordered_set>

using namespace std;

int main(){
    int n,m;
    scanf("%d%d",&n,&m);
    vector<int> edge[n+1];
    for(int i=0;i<m;i++){
        int a,b;
        scanf("%d%d",&a,&b);
        edge[a].push_back(b);
        edge[b].push_back(a);
    }
    unordered_set<int> current={1};
    unordered_set<int> visited={1};
    unordered_set<int> last={1};
    int count=0;
    while(1){
        unordered_set<int> next;
        for(auto i:current){
            for(auto j:edge[i]){
                if(visited.find(j)==visited.end()){
                    next.insert(j);
                }
            }
        }
        if(next.size()==0){
            break;
        }
        if(last==next){
            printf("-1");
            return 0;
        }
        last=current;
        current=next;
        visited.insert(current.begin(),current.end());
        count++;
    }
    printf("%d",count);
}
