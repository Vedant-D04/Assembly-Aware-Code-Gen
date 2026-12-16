#include<cstdio>
#define LL long long
using namespace std;
int n,k;
int b[19];
int s[1<<19],c[1<<19];
int main(){
	int i,j,m,t,p,all=0;
	scanf("%d%d",&n,&k);
	for(i=0;i<k;i++)scanf("%d",&b[i]),all|=(1<<b[i]);
	s[0]=0;c[0]=1; m=1;
	for(i=0;i<n;i++){
		t=m*2;
		for(j=0;j<m;j++){
			s[j+t]=s[j]+(1<<i);c[j+t]=c[j];
			if(all&(1<<i))c[j+t]|=1;
		}
		m=t;
	}
	for(i=0;i<m;i++){
		if(c[i]){
			printf("%d:",s[i]);
			p=0;
			for(j=0;j<n;j++)
				if(s[i]&(1<<j)){
					if(p)printf(" ");
					printf("%d",j);
					p=1;
				}
			printf("\n");
		}
	}
	return 0;
}
