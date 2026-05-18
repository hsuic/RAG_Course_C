#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	float fa, fb, fc, fd, fx;
	printf("請輸入 a 的值: ");
	scanf("%f",&fa);
	printf("請輸入 b 的值: ");
	scanf("%f",&fb);
	printf("請輸入 c 的值: ");
	scanf("%f",&fc);
	printf("請輸入 d 的值: ");
	scanf("%f",&fd);
	fx = fa*fc + fb*fd;
	printf("x = (a,b)*(c,d) = %f\n",fx);
	system("pause");
	return(0);
}