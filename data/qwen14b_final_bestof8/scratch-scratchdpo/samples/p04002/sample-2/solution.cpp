#include<cstdio>
#define INF (int)1e9
typedef long long ll;
ll H,W,N,ans[10];
int A,B,a,b,c,d;
int main(){
	scanf("%d%d%d",&H,&W,&N);
	for(int i=0;i<N;i++){
		scanf("%d%d",&A,&B);
		a=A-3;b=B-3;c=A+3;d=B+3;
		a=(a<1)?1:a;b=(b<1)?1:b;c=(c>H)?H:c;d=(d>W)?W:d;
		ans[(c-A+1)*(d-B+1)]++;
		ans[0]+=((A-a)*(B-b));
		ans[1]+=(3*(A-a)+(B-b))*(c-A)-(A-a);
		ans[2]+=(A-a)*3*(d-B);
		ans[3]+=(A-a)*(c-A+1);
		ans[4]+=(3*(B-b)+(c-A))*(d-B)-(B-b);
		ans[5]+=(3*(A-a)+(d-B))*(c-A);
		ans[6]+=(A-a)*3*(d-B+1);
		ans[7]+=(B-b)*(c-A+1);
		ans[8]+=(3*(B-b)+(A-a))*(d-B);
		ans[9]+=(3*(A-a)+(B-b))*(d-B+1);
	}
	for(int i=0;i<10;i++)printf("%lld\n",ans[i]);
	return 0;
}
