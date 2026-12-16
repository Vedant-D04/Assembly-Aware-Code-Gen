#include<stdio.h>
int a[100][7];
int main(){
	int i,j,k,n,t,x;
	scanf("%d",&n);
	for(i=0;i<n;i++){
		scanf("%d%d%d%d%d%d",&a[i][1],&a[i][2],&a[i][3],&a[i][4],&a[i][5],&a[i][6]);
	}
	for(i=0;i<n;i++){
		for(j=i+1;j<n;j++){
			t=0;
			for(k=1;k<=6;k++){
				x=a[i][k];
				if(x==a[j][1]||x==a[j][2]||x==a[j][3]||x==a[j][4]||x==a[j][5]||x==a[j][6]){
					t++;
				}
			}
			if(t==6){
				printf("No\n");
				return 0;
			}
		}
	}
	printf("Yes\n");
	return 0;
}
