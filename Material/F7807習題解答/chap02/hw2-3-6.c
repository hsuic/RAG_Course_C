#include <stdio.h>
#include <stdlib.h>
#include <math.h>
int main(void)
{
	float fa, fb, ft;
	printf("請輸入 a 的值: ");
	scanf("%f",&fa);
	printf("請輸入 b 的值: ");
	scanf("%f",&fb);
	ft= pow(fa*fa + fb*fb, 0.5) ;
	printf("t = (a^2 +b^2)^0.5 = %f\n",ft);
	system("pause");
	return(0);
}