#include<cstdio>
using namespace std;
int h[10];
int main(){
	for(int i=0;i<10;i++){
		scanf("%d",&h[i]);
	}
	for(int i=0;i<9;i++){
		for(int j=i+1;j<10;j++){
			if(h[i]<h[j]){
				int t=h[i];
				h[i]=h[j];
				h[j]=t;
			}
		}
	}
	printf("%d\n%d\n%d",h[0],h[1],h[2]);
}
