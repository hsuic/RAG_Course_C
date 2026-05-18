#include <stdio.h>
#include <stdlib.h>
#define INCH 12 
#define CM 2.54

int main(void)
{
    float fFeet,fCm;
	printf("請問需要多少英呎轉換成公分? ");
	scanf("%f",&fFeet);
	printf("%1.4f 英呎為 %1.4f公分\n",fFeet,INCH*CM*fFeet);
	printf("請問需要多少公分轉換成英呎? ");
	scanf("%f",&fCm);
	printf("%1.4f 公分為 %1.4f英呎\n",fCm,fCm/INCH/CM);

	system("pause");
	return(0);
} 