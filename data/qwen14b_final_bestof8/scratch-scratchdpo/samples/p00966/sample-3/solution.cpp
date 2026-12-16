#include<cstdio>
#define MAX 1000
#define NMAX 1000000000
int main(){
	int n,a,b,q;
	scanf("%d%d%d%d",&n,&a,&b,&q);
	int x[MAX],z[MAX];
	char c[MAX];
	for(int i=0;i<a;i++){
		scanf("%d %c",&x[i],&c[i]);
	}
	int y[MAX],h[MAX];
	for(int i=0;i<b;i++){
		scanf("%d%d",&y[i],&h[i]);
	}
	for(int i=0;i<q;i++){
		scanf("%d",&z[i]);
	}
	for(int i=0;i<q;i++){
		bool flag=false;
		for(int j=0;j<a;j++){
			if(x[j]==z[i]){
				printf("%c",c[j]);
				flag=true;
				break;
			}
		}
		if(!flag){
			for(int j=0;j<b;j++){
				if(z[i]>=y[j]&&z[i]<y[j]+(y[j+1]-y[j])){
					int pos=z[i]-y[j]+h[j];
					for(int k=0;k<a;k++){
						if(pos==x[k]){
							printf("%c",c[k]);
							flag=true;
							break;
						}
					}
					if(flag)break;
				}
			}
		}
		if(!flag)printf("?");
	}
	return 0;
}
