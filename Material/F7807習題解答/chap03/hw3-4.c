#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	float x, y, z;
	printf("連續輸入三個浮點數:\n");
	scanf("%f%f%f",&x,&y,&z);
	printf("%12.1f\n",x);
	printf("%13.2f\n",y);
	printf("%14.3f\n",z);
	system("pause");
	return(0);
}
