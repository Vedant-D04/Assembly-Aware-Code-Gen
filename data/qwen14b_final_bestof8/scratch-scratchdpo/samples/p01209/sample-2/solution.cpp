#include<cstdio>
int main(){
	int N,M;
	char str[13];
	while(scanf("%d %s",&N,str)!=EOF){
		if(N==0&&str[0]=='0')break;
		long long t=0;
		int len=strlen(str);
		for(int i=len-1;i>=0;i--){
			if(str[i]<='9'){
				t+=str[i]-'0';
			}else{
				t+=str[i]-'A'+10;
			}
			if(i!=0)t*=N;
		}
		M=t;
		int cnt=0;
		for(int i=1;i<=M;i*=N){
			cnt+=M/i;
		}
		printf("%d\n",cnt);
	}
	return 0;
}
