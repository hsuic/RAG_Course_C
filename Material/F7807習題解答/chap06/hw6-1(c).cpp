#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int n,i; 
	double sum = 0;
	double item;
	printf("請輸入一個大於 1 的整數值：");
	scanf("%d",&n);
	for(i = 2 ; i <= n ; i++) {
		if( i%2 == 0 ) item = 1.0 - ((double)(i-1)/i);
		else item = 1 + ((double)(i-1)/i);	
		sum += item;
	}
	printf("總累加結果 : %f\n", sum);
	system("pause"); return(0);
}