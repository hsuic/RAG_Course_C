#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	float fa,fb;
	float fx;
	printf("請輸入 a 的值: ");
	scanf("%f",&fa);
	printf("請輸入 b 的值: ");
	scanf("%f",&fb);
	fx = (2*fa + fb)/(2*fb+fa);
	printf("x=(2a+b)/(2b+a) = %f\n",fx);
	system("pause");
	return(0);
}