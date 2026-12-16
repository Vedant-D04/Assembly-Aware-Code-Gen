#include<cstdio>
char x[101],y[101];
int main(){
	int n;
	scanf("%d",&n);
	while(n--){
		scanf("%s%s",x,y);
		int i,j,k=0,mx,flag=0;
		for(i=strlen(x)-1,j=strlen(y)-1;i>=0||j>=0;i--,j--)if((x[i]-'0')+(y[j]-'0')+k>9)flag=1;
		if(flag){
			printf("overflow\n");
			continue;
		}
		mx=strlen(x)>strlen(y)?strlen(x):strlen(y);
		for(i=strlen(x)-1,j=strlen(y)-1,k=0;k<mx;k++,i--,j--){
			x[k]=(i>=0?x[i]-'0':0)+(j>=0?y[j]-'0':0)+k>=10?((x[k]+=(i>=0?x[i]-'0':0)+(j>=0?y[j]-'0':0)+k-10)+'0':'0';
		}
		x[k]=0;
		for(i=strlen(x)-1;i>=0;i--)printf("%c",x[i]);
		printf("\n");
	}
}
