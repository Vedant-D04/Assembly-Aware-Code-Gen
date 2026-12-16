#include<cstdio>
int n,m;
int s[110],b[110][110];
void dfs(int k,int t){
	if(k==n){
		for(int i=0;i<m;i++)
			if(s[i]<t*b[k][i])
				return;
		printf("Yes\n");
		exit(0);
	}
	for(int i=0;i<=s[k]/b[k][i];i++){
		s[k]-=b[k][i]*i;
		dfs(k+1,t*i);
		s[k]+=b[k][i]*i;
	}
}
int main(){
	while(~scanf("%d%d",&n,&m)){
		if(n==0&&m==0)
			break;
		for(int i=0;i<m;i++)
			scanf("%d",s+i);
		for(int i=0;i<n;i++)
			for(int j=0;j<m;j++)
				scanf("%d",b[i]+j);
		dfs(0,1);
		printf("No\n");
	}
}
