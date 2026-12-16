#include<cstdio>
#include<cstring>
char s[100];
int n,a[36],b[36],c[36];
void bubble(){
	int i,j;
	for(i=0;i<n-1;++i){
		for(j=n-1;j>i;--j){
			if(a[j]<a[j-1]){
				int tmp=a[j];a[j]=a[j-1];a[j-1]=tmp;
				tmp=b[j];b[j]=b[j-1];b[j-1]=tmp;
				tmp=c[j];c[j]=c[j-1];c[j-1]=tmp;
			}
		}
	}
}
void select(){
	int i,j,t,t1,t2;
	for(i=0;i<n;++i){
		t=t1=t2=i;
		for(j=i;j<n;++j){
			if(a[j]<a[t]){t=t1=t2=j;}
			else if(a[j]==a[t]&&c[j]<c[t2]){t1=t;t2=j;}
		}
		if(t!=i){
			int tmp=a[t];a[t]=a[i];a[i]=tmp;
			tmp=b[t];b[t]=b[i];b[i]=tmp;
			tmp=c[t];c[t]=c[i];c[i]=tmp;
		}
	}
}
int main(){
	scanf("%d",&n);
	int i;
	for(i=0;i<n;++i){
		scanf("%s",s);
		if(s[0]=='H')a[i]=10*(s[1]-'0');
		else if(s[0]=='C')a[i]=20*(s[1]-'0');
		else if(s[0]=='S')a[i]=30*(s[1]-'0');
		else a[i]=40*(s[1]-'0');
		b[i]=a[i];
		c[i]=i;
	}
	bubble();
	for(i=0;i<n;++i)printf("%c%c ",(a[i]/10==1)?'H':(a[i]/10==2)?'C':(a[i]/10==3)?'S':'D',a[i]%10+'0');
	puts("Stable");
	select();
	for(i=0;i<n;++i)printf("%c%c ",(a[i]/10==1)?'H':(a[i]/10==2)?'C':(a[i]/10==3)?'S':'D',a[i]%10+'0');
	for(i=0;i<n-1;++i)
		if(b[i]==b[i+1]&&c[i]>c[i+1]){puts("Not stable");return 0;}
	puts("Stable");
	return 0;
}
