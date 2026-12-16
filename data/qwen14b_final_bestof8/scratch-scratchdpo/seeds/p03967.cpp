#include <iostream>
using namespace std;
#define ll long long
int g,p,a,b;
int main()
{	
	string s;
	cin >> s;
	
	for(int i=0; i<s.size(); i++)
	{
		if(s[i]=='g')
		{
			if(p<g)
			p++,a++;
			else
			g++;
		}
		else if(s[i]=='p')
		{
			if(p<g)
			p++;
			else
			g++,b++;
		}
	}
	cout << a-b;
}