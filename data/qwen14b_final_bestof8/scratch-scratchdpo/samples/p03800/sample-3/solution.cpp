#include<cstdio>
int N,s[100001],p,tt;
char ans[100001];
int main(){
	scanf("%d",&N);
	scanf("%s",s);
	for(int i=0;i<N;++i){
		if(p==0){
			ans[i]='S';
			p=1;
			continue;
		}
		if(s[i]=='o'){
			if(ans[i-1]=='S')ans[i]='S';
			else ans[i]='W';
		}else{
			if(ans[i-1]=='S')ans[i]='W';
			else ans[i]='S';
		}
		if(i!=0&&ans[i]!=ans[(i-1+N)%N]){
			printf("-1\n");
			return 0;
		}
	}
	if(ans[0]!=ans[N-1]){
		printf("-1\n");
		return 0;
	}
	printf("%s\n",ans);
}
