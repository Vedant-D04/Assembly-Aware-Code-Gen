#include<cstdio>
using namespace std;
int n,m,a,b,cnt;
bool p[10005];
int main(){
	scanf("%d",&n);
	while(n!=EOF){
		cnt=0;
		for(int i=2;i<=n;i++)p[i]=true;
		for(int i=2;i*i<=n;i++)
			if(p[i])
				for(int j=i*i;j<=n;j+=i)
					p[j]=false;
		a=1;b=n;
		while(a<=b){
			if(p[a]&&p[b])cnt++;
			a++;b--;
		}
		printf("%d\n",cnt);
		scanf("%d",&n);
	}
	return 0;
}
