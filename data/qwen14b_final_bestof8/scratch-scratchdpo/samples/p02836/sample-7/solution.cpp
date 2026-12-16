#include<cstdio>
int n,a,b;
char s[105];
int main(){
scanf("%s",s);
n=strlen(s);
a=0;
for(b=0;b<n/2;++b)
if(s[b]!=s[n-b-1])++a;
printf("%d\n",a);
return 0;
}
