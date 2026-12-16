#include<cstdio>
using namespace std;
int p[200000];
bool v[200000];
int main(){
	int i,j,n,cnt;
	v[1]=1;p[0]=0;
	for(i=2;i<=32767;i++){
		if(!v[i])p[++p[0]]=i;
		for(j=1;j<=p[0]&&p[j]*i<=32767;j++){
			v[p[j]*i]=1;
			if(i%p[j]==0)break;
		}
	}
	while(scanf("%d",&n),n){
		cnt=0;
		for(i=1;p[i]<=n/2;i++)
			if(!v[n-p[i]])cnt++;
		printf("%d\n",cnt);
	}
	return 0;
}
