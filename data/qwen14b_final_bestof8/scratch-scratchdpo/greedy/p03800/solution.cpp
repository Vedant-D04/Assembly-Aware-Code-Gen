#include<cstdio>
int n;
char s[100005];
char ans[100005];
int main(){
	scanf("%d%s",&n,s);
	if(s[0]==s[n-1]){
		if(s[0]=='o'){
			printf("-1\n");
			return 0;
		}
		ans[0]='W';
		ans[n-1]='S';
		for(int i=1;i<n-1;++i){
			if(s[i]=='o')ans[i]=ans[i-1];
			else ans[i]=(ans[i-1]=='S'?'W':'S');
		}
	}else{
		if(s[0]=='x'){
			printf("-1\n");
			return 0;
		}
		ans[0]='S';
		ans[n-1]='W';
		for(int i=1;i<n-1;++i){
			if(s[i]=='o')ans[i]=ans[i-1];
			else ans[i]=(ans[i-1]=='S'?'W':'S');
		}
	}
	for(int i=0;i<n;++i)printf("%c",ans[i]);
	return 0;
}
