#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	float fa,fb;
	printf("請輸入 a 的值: ");
	scanf("%f",&fa);
	printf("請輸入 b 的值: ");
	scanf("%f",&fb);
	printf("2a + b = %f\n",2*fa+fb);
	system("pause");
	return(0);
}