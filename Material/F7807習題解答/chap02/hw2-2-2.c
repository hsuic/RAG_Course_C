#include <stdio.h>
#include <stdlib.h>
#define KG 0.454

int main(void)
{
    float fPound,fKg;
	printf("請問需要多少磅轉換成公斤? ");
	scanf("%f",&fPound);
	printf("%1.5f 磅為 %1.5f公斤\n",fPound,fPound*KG);
	printf("請問需要多少公斤轉換成磅? ");
	scanf("%f",&fKg);
	printf("%1.5f 公斤為 %1.5f磅\n",fKg,fKg/KG);

	system("pause");
	return(0);
}