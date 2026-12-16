#include<cstdio>
#include<cstring>
char s[200005];
int main(){
	int n;
	scanf("%d%s",&n,s);
	int cnt[26];
	memset(cnt,0,sizeof(cnt));
	for(int i=0;i<n;i++)cnt[s[i]-'a']++;
	for(int i=0;i<26;i++)printf("%d ",cnt[i]*n);
	return 0;
}
