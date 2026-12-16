#include <stdio.h>

int main(){
	int n,m;
	scanf("%d %d",&n,&m);
	int a[30];
	for(int i=0;i<m;i++){
		a[i]=1;
	}
	for(int i=0;i<n;i++){
		int ki;
		scanf("%d",&ki);
		int b[ki];
		for(int j=0;j<ki;j++){
			scanf("%d",&b[j]);
		}
		for(int j=0;j<m;j++){
			int flag=0;
			for(int k=0;k<ki;k++){
				if(b[k]==j+1){
					flag=1;
					break;
				}
			}
			if(flag==0){
				a[j]=0;
			}
		}
	}
	int count=0;
	for(int i=0;i<m;i++){
		if(a[i]==1){
			count++;
		}
	}
	printf("%d",count);
	return 0;
}
