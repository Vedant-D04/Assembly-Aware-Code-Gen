#include<cstdio>
int a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z;
int main()
{
	scanf("%d",&a);
	scanf("%d%d%d",&b,&c,&d);
	if(a==3)
	{
		if(b>c && b>d)
			printf("%d\n",b/2+c+d);
		else if(c>b && c>d)
			printf("%d\n",c/2+b+d);
		else
			printf("%d\n",d/2+b+c);
	}
	scanf("%d",&e);
	if(a==4)
	{
		if(b>c && b>d && b>e)
			printf("%d\n",b/2+c+d+e);
		else if(c>b && c>d && c>e)
			printf("%d\n",c/2+b+d+e);
		else if(d>b && d>c && d>e)
			printf("%d\n",d/2+b+c+e);
		else
			printf("%d\n",e/2+b+c+d);
	}
	scanf("%d%d",&f,&g);
	if(a==5)
	{
		if(b>c && b>d && b>e && b>f)
			printf("%d\n",b/2+c+d+e+f);
		else if(c>b && c>d && c>e && c>f)
			printf("%d\n",c/2+b+d+e+f);
		else if(d>b && d>c && d>e && d>f)
			printf("%d\n",d/2+b+c+e+f);
		else if(e>b && e>c && e>d && e>f)
			printf("%d\n",e/2+b+c+d+f);
		else
			printf("%d\n",f/2+b+c+d+e);
	}
	scanf("%d%d%d",&h,&i,&j);
	if(a==6)
	{
		if(b>c && b>d && b>e && b>f && b>g)
			printf("%d\n",b/2+c+d+e+f+g);
		else if(c>b && c>d && c>e && c>f && c>g)
			printf("%d\n",c/2+b+d+e+f+g);
		else if(d>b && d>c && d>e && d>f && d>g)
			printf("%d\n",d/2+b+c+e+f+g);
		else if(e>b && e>c && e>d && e>f && e>g)
			printf("%d\n",e/2+b+c+d+f+g);
		else if(f>b && f>c && f>d && f>e && f>g)
			printf("%d\n",f/2+b+c+d+e+g);
		else
			printf("%d\n",g/2+b+c+d+e+f);
	}
	scanf("%d%d%d%d",&k,&l,&m,&n);
	if(a==7)
	{
		if(b>c && b>d && b>e && b>f && b>g && b>h)
			printf("%d\n",b/2+c+d+e+f+g+h);
		else if(c>b && c>d && c>e && c>f && c>g && c>h)
			printf("%d\n",c/2+b+d+e+f+g+h);
		else if(d>b && d>c && d>e && d>f && d>g && d>h)
			printf("%d\n",d/2+b+c+e+f+g+h);
		else if(e>b && e>c && e>d && e>f && e>g && e>h)
			printf("%d\n",e/2+b+c+d+f+g+h);
		else if(f>b && f>c && f>d && f>e && f>g && f>h)
			printf("%d\n",f/2+b+c+d+e+g+h);
		else if(g>b && g>c && g>d && g>e && g>f && g>h)
			printf("%d\n",g/2+b+c+d+e+f+h);
		else
			printf("%d\n",h/2+b+c+d+e+f+g);
	}
	scanf("%d%d%d%d%d",&i,&j,&k,&l,&m);
	if(a==8)
	{
		if(b>c && b>d && b>e && b>f && b>g && b>h && b>i)
			printf("%d\n",b/2+c+d+e+f+g+h+i);
		else if(c>b && c>d && c>e && c>f && c>g && c>h && c>i)
			printf("%d\n",c/2+b+d+e+f+g+h+i);
		else if(d>b && d>c && d>e && d>f && d>g && d>h && d>i)
			printf("%d\n",d/2+b+c+e+f+g+h+i);
		else if(e>b && e>c && e>d && e>f && e>g && e>h && e>i)
			printf("%d\n",e/2+b+c+d+f+g+h+i);
		else if(f>b && f>c && f>d && f>e && f>g && f>h && f>i)
			printf("%d\n",f/2+b+c+d+e+g+h+i);
		else if(g>b && g>c && g>d && g>e && g>f && g>h && g>i)
			printf("%d\n",g/2+b+c+d+e+f+h+i);
		else if(h>b && h>c && h>d && h>e && h>f && h>g && h>i)
			printf("%d\n",h/2+b+c+d+e+f+g+i);
		else
			printf("%d\n",i/2+b+c+d+e+f+g+h);
	}
	scanf("%d%d%d%d%d%d",&j,&k,&l,&m,&n,&o);
	if(a==9)
	{
		if(b>c && b>d && b>e && b>f && b>g && b>h && b>i && b>j)
			printf("%d\n",b/2+c+d+e+f+g+h+i+j);
		else if(c>b && c>d && c>e && c>f && c>g && c>h && c>i && c>j)
			printf("%d\n",c/2+b+d+e+f+g+h+i+j);
		else if(d>b && d>c && d>e && d>f && d>g && d>h && d>i && d>j)
			printf("%d\n",d/2+b+c+e+f+g+h+i+j);
		else if(e>b && e>c && e>d && e>f && e>g && e>h && e>i && e>j)
			printf("%d\n",e/2+b+c+d+f+g+h+i+j);
		else if(f>b && f>c && f>d && f>e && f>g && f>h && f>i && f>j)
			printf("%d\n",f/2+b+c+d+e+g+h+i+j);
		else if(g>b && g>c && g>d && g>e && g>f && g>h && g>i && g>j)
			printf("%d\n",g/2+b+c+d+e+f+h+i+j);
		else if(h>b && h>c && h>d && h>e && h>f && h>g && h>i && h>j)
			printf("%d\n",h/2+b+c+d+e+f+g+i+j);
		else if(i>b && i>c && i>d && i>e && i>f && i>g && i>h && i>j)
			printf("%d\n",i/2+b+c+d+e+f+g+h+j);
		else
			printf("%d\n",j/2+b+c+d+e+f+g+h+i);
	}
	scanf("%d%d%d%d%d%d%d",&k,&l,&m,&n,&o,&p,&q);
	if(a==10)
	{
		if(b>c && b>d && b>e && b>f && b>g && b>h && b>i && b>j && b>k)
			printf("%d\n",b/2+c+d+e+f+g+h+i+j+k);
		else if(c>b && c>d && c>e && c>f && c>g && c>h && c>i && c>j && c>k)
			printf("%d\n",c/2+b+d+e+f+g+h+i+j+k);
		else if(d>b && d>c && d>e && d>f && d>g && d>h && d>i && d>j && d>k)
			printf("%d\n",d/2+b+c+e+f+g+h+i+j+k);
		else if(e>b && e>c && e>d && e>f && e>g && e>h && e>i && e>j && e>k)
			printf("%d\n",e/2+b+c+d+f+g+h+i+j+k);
		else if(f>b && f>c && f>d && f>e && f>g && f>h && f>i && f>j && f>k)
			printf("%d\n",f/2+b+c+d+e+g+h+i+j+k);
		else if(g>b && g>c && g>d && g>e && g>f && g>h && g>i && g>j && g>k)
			printf("%d\n",g/2+b+c+d+e+f+h+i+j+k);
		else if(h>b && h>c && h>d && h>e && h>f && h>g && h>i && h>j && h>k)
			printf("%d\n",h/2+b+c+d+e+f+g+i+j+k);
		else if(i>b && i>c && i>d && i>e && i>f && i>g && i>h && i>j && i>k)
			printf("%d\n",i/2+b+c+d+e+f+g+h+j+k);
		else if(j>b && j>c && j>d && j>e && j>f && j>g && j>h && j>i && j>k)
			printf("%d\n",j/2+b+c+d+e+f+g+h+i+k);
		else
			printf("%d\n",k/2+b+c+d+e+f+g+h+i+j);
	}
	return 0;
}
