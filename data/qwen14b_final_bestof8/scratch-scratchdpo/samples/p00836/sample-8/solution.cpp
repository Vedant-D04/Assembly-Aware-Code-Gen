#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
#define N 10005
int n,p[N],k;
bool b[N];
void s(){
	for(int i=2;i<N;i++){
		if(!b[i]){
			p[k++]=i;
			for(int j=i+i;j<N;j+=i)b[j]=1;
		}
	}
}
int main(){
	s();
	while(scanf("%d",&n),n){
		int ans=0;
		for(int i=0;i<k;i++){
			int t=0;
			for(int j=i;j<k;j++){
				t+=p[j];
				if(t==n){ans++;break;}
				if(t>n)break;
			}
		}
		printf("%d\n",ans);
	}
	return 0;
}
