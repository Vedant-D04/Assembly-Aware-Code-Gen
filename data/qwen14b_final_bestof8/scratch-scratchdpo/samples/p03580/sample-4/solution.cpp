#include <cstdio>
int main(){
    int N;
    scanf("%d",&N);
    char s[N+1];
    scanf("%s",s);
    int ans=0;
    for(int i=0;i<N-2;i++){
        if(s[i]=='1' && s[i+1]=='0' && s[i+2]=='1'){
            ans++;
            s[i]='0';
            s[i+2]='0';
        }
    }
    printf("%d",ans);
}
