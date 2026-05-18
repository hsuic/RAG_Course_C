#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	float fx, fy;
	printf("請輸入 x 的值: ");
	scanf("%f",&fx);
	printf("請輸入 y 的值: ");
	scanf("%f",&fy);
	printf("(2x+y)/(2x-y) = %f\n",(2.0f*fx+fy)/(2.0f*fx-fy));
	system("pause");
	return(0);
}