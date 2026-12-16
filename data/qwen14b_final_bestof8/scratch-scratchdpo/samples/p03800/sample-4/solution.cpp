#include<cstdio>
#include<cstring>
char ans[100001];
int main(){
	int n;scanf("%d",&n);
	char s[100001];scanf("%s",s);
	ans[0]=s[0]=='o'?'S':'W';
	for(int i=1;i<n;++i){
		if(s[i]=='o'){
			if(ans[i-1]=='S')ans[i]='S';
			else ans[i]='W';
		}
		else{
			if(ans[i-1]=='S')ans[i]='W';
			else ans[i]='S';
		}
	}
	if(ans[n-1]=='o'){
		if(ans[0]!=ans[n-2])printf("-1\n");
		else printf("%s\n",ans);
	}
	else{
		if(ans[0]==ans[n-2])printf("-1\n");
		else printf("%s\n",ans);
	}
}
