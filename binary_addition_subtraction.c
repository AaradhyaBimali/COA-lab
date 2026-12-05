//Addition and subtraction of two unsigned binary integer
#include <stdio.h>
#include <conio.h>
int binary(int a,int b)
{
	int i=0,a1,b1,c=0,sum[4];
	while(a!=0 || b!=0)
	{
		a1=a%10;	
		b1=b%10;
		sum[i]=(a1+b1+c)%2;
		c=(a1+b1+c)/2;
		i=i+1;
		a=a/10;
		b=b/10;
	}
	sum[i]=c;
	while(i>=0)
	{
	printf("%d",sum[i]);
	i=i-1;
	}
}
int main()
	{
		int a,b;
		printf("Enter first binary number");
		scanf("%d",&a);
		printf("Enter second binary number");
		scanf("%d",&b);
		binary(a,b);
		return 0;
	}
	
