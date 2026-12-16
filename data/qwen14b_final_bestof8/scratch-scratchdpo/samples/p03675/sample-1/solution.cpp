#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <ctime>
#include <algorithm>
#include <iostream>

using namespace std;

int main(){
	int n;
	scanf("%d",&n);
	for(int i=0;i<n/2;i++){
		int x,y;
		scanf("%d%d",&x,&y);
		printf("%d ",y);
	}
	if(n%2==1){
		int x;
		scanf("%d",&x);
		printf("%d ",x);
	}
	for(int i=n-1-(n/2);i>=0;i--){
		int x,y;
		scanf("%d%d",&x,&y);
		printf("%d ",x);
	}
	return 0;
}
