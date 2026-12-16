#include<cstdio>
#include<vector>
using namespace std;
vector<int> v[100001];
int n,m,vis[100001],cnt=0,flag=0;
void dfs(int x){
    for(int i=0;i<v[x].size();i++){
        int y=v[x][i];
        if(!vis[y]){
            vis[y]=1;
            dfs(y);
        }
    }
}
int main(){
    scanf("%d%d",&n,&m);
    for(int i=0;i<m;i++){
        int x,y;
        scanf("%d%d",&x,&y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    vis[1]=1;
    dfs(1);
    for(int i=1;i<=n;i++){
        if(!vis[i]){
            flag=1;
            break;
        }
    }
    if(flag){
        printf("-1\n");
        return 0;
    }
    int ans=0;
    vector<int> current,found;
    current.push_back(1);
    while(current.size()!=n){
        found.clear();
        for(int i=0;i<current.size();i++){
            for(int j=0;j<v[current[i]].size();j++){
                int x=v[current[i]][j];
                if(!vis[x]){
                    vis[x]=1;
                    found.push_back(x);
                }
            }
        }
        current=found;
        cnt++;
        if(cnt>=n){
            printf("-1\n");
            return 0;
        }
    }
    printf("%d\n",cnt);
    return 0;
}
