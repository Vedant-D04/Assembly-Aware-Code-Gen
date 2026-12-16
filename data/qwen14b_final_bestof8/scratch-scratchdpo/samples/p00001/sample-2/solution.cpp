#include<cstdio>
int h[10];
int main(){
	for(int i=0;i<10;i++)scanf("%d",h+i);
	for(int i=0;i<3;i++){
		int idx=i;
		for(int j=i+1;j<10;j++)
			if(h[j]>h[idx])idx=j;
		printf("%d\n",h[idx]);
		h[idx]=-1;
	}
	return 0;
}
