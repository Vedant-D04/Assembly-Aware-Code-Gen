#include<cstdio>
char s[400010],*p=s,*q=s;
int n,m,ans[26];
main(){
    for(;scanf("%c",&*p)~0&&*p!='\n';p++);
    n=p-s;
    m=n/2;
    for(p=q=s+m;p<s+n;p++)if(*p==*q)*q=0;
    for(q=s;q<s+n;q++)ans[*q-'a']++;
    for(p=s;p<q;p++)printf("%d ",ans[*p-'a']);
}
