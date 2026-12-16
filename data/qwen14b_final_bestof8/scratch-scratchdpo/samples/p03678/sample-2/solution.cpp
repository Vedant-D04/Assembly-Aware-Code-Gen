#include<cstdio>
using namespace std;
char s[200001];
int main(){
	int n,m,l,r;
	scanf("%d%d%d%d",&n,&m,&l,&r);
	for(int i=1;i<=n;i++){
		scanf(" %c",&s[i]);
	}
	int len=n/2;
	int pos1=l%len;
	if(pos1==0)pos1=len;
	int pos2=r%len;
	if(pos2==0)pos2=len;
	int cnt[26]={0};
	for(int i=pos1;i<=len;i++){
		cnt[s[i]-'a']++;
	}
	for(int i=1;i<pos2;i++){
		cnt[s[i]-'a']++;
	}
	int repeat=(r-l+1)/len;
	for(int i=0;i<26;i++){
		cnt[i]*=repeat;
	}
	for(int i=0;i<26;i++){
		printf("%d ",cnt[i]);
	}
	return 0;
}
