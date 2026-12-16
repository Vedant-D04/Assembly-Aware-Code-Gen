#include<cstdio>
#include<cstring>
char s[200005];
int n,a,b,ans[26],t;
main(){
scanf("%s%d%d",s+1,&a,&b);
n=strlen(s+1);
if(a>n*2)return !puts("0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0");
if(b<=n*2)return !printf("%d ",ans[s[b%n]-'a']);
for(t=0;t<26;++t)a+=ans[t]=!strcmp(s+1,s+n+1+t),b+=ans[t];
for(t=0;t<26;++t)printf("%d ",ans[t]*(b-a+1)/n);
}
