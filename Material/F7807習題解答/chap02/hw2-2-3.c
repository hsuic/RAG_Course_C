#include <stdio.h>
#include <stdlib.h>
#define GROUND 0.3025

int main(void)
{
    float fLength,fWidth,fGround;
	printf("請問需要多少平方公尺轉換成坪?\n");
	printf("長: ");
	scanf("%f",&fLength);
	printf("寬: ");
	scanf("%f",&fWidth);
	printf("%1.5f 平方公尺為 %1.5f坪\n",fLength*fWidth,fLength*fWidth*GROUND);
	printf("請問需要多少坪轉換成平方公尺?\n");
	scanf("%f",&fGround);
	printf("%1.5f 坪為 %1.5f平方公尺\n",fGround,fGround/GROUND);
	
	system("pause");
	return(0);
}