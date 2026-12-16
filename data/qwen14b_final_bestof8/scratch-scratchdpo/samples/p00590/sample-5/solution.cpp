#include <stdio.h>
int main()
{
	int n;
	while(scanf("%d",&n)!=EOF){
		int c=0;
		for(int i=2;i<=n/2;i++){
			int s=0,t=0;
			for(int j=2;j<i;j++)
				if(i%j==0){s=1;break;}
			for(int j=2;j<n-i+1;j++)
				if((n-i+1)%j==0){t=1;break;}
			if(s+t==0)c++;
		}
		printf("%d\n",c);
	}
	return 0;
}
