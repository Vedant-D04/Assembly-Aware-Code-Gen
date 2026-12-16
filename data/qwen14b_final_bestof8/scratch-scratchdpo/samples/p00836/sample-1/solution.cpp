#include<cstdio>
int n, a[10000], s, k;
int main(){
	while(scanf("%d", &n) && n){
		k=0;
		for(int i=0; i<n; i++)
			a[i]=0;
		for(int i=2; i<=n; i++){
			if(!a[i-1]){
				for(int j=i+i; j<=n; j+=i)
					a[j-1]=1;
				if(i==2 || i%6==1 || i%6==5)
					s++, a[s-1]=i;
			}
		}
		for(int i=0; i<s; i++)
			for(int j=i, t=0; j<s; j++){
				t+=a[j];
				if(t==n) k++;
				else if(t>n) break;
			}
		printf("%d\n", k);
	}
	return 0;
}
