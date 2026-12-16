#include<cstdio>
char s[55];int n,c;
int main(){
scanf("%d%s",&n,s);
for(int i=1;i<n-1;i++)c+=s[i-1]=='A'&&s[i]=='B'&&s[i+1]=='C';
printf("%d",c);
}
