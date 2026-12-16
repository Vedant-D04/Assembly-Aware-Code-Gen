#include <stdio.h>
int main(){
    int n;
    scanf("%d",&n);
    char s[500001];
    scanf("%s",s+1);
    int ans=0;
    for(int i=1;i<n-1;i++)
        if(s[i]=='0'&&s[i-1]=='1'&&s[i+1]=='1'){
            ans++;
            s[i-1]=s[i+1]='0';
            s[i]='1';
        }
    printf("%d\n",ans);
    return 0;
}
