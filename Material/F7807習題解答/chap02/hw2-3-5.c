#include <stdio.h>
#include <stdlib.h>
#include <math.h>
int main(void)
{
	float fa,fb,fc,fx,fy;
	printf("請輸入 a 的值: ");
	scanf("%f",&fa);
	printf("請輸入 b 的值: ");
	scanf("%f",&fb);
	printf("請輸入 c 的值: ");
	scanf("%f",&fc);
	printf("請輸入 x 的值: ");
	scanf("%f",&fx);
	fy = fa* (fx*fx)+ fb*fx +fc;
	printf("y = ax^2 + bx + c = %f\n",fy);
	system("pause");
	return(0);
}