#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	float fx, fy;
	printf("請輸入 x 的值: ");
	scanf("%f",&fx);
	printf("請輸入 y 的值: ");
	scanf("%f",&fy);
	printf("(x^2+y^2)/(x^2-y^2) = %f\n",(fx*fx+fy*fy)/(fx*fx-fy*fy));
	system("pause");
	return(0);
}