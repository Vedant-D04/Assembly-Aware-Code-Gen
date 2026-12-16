#include<cstdio>
const int MOD=998244353;
int N,K,P[305],T[305][305];
char S[305];
int main(){
	int i,j,k,x,y;
	scanf("%s%d",S,&K);
	for(i=0;i<=N;i++)P[i]=1;
	for(k=1;k<=K;k++){
		x=0;y=0;
		for(i=1;i<=N;i++){
			if(S[i-1]=='0')x=(x+T[i-1][i])%MOD;
			else y=(y+P[i-1])%MOD;
			T[i][i]=x;
			P[i]=(P[i]+y)%MOD;
		}
	}
	printf("%d\n",P[N]);
	return 0;
}
