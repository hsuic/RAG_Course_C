#include <stdio.h>
#include <stdlib.h>
#define PI 3.1415926
int main(void)
{
	float fRadius;
	printf("請輸入圓半徑: ");
	scanf("%f",&fRadius);
	printf("此圓周長為: %f\n",fRadius*2*PI);
	printf("此圓面積為: %f\n",fRadius*fRadius*PI);
	system("pause");
	return(0);
}