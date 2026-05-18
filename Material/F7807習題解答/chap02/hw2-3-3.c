#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	float fa, fb;
	printf("請輸入 a 的值: ");
	scanf("%f",&fa);
	printf("請輸入 b 的值: ");
	scanf("%f",&fb);
	printf("(a+3)(b-5) = %f\n",(fa+3)*(fb-5));
	system("pause");
	return(0);
}