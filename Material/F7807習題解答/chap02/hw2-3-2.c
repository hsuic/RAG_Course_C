#include <stdio.h>
#include <stdlib.h>
#include <math.h>
int main(void)
{
	float fa, fb, fx;
	printf("請輸入 a 的值: ");
	scanf("%f",&fa);
	printf("請輸入 b 的值: ");
	scanf("%f",&fb);
	fx = fa*fa + fb*fb;
	printf("x = a^2 + b^2 = %f\n",fx);
	system("pause");
	return(0);
}