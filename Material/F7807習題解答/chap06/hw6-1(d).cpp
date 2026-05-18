#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int n,i; 
	double a = -1.0/3.0;
	double sum = 1;
	double mul = 1;
	printf("請輸入一個整數值：");
	scanf("%d",&n);
	for(i = 1; i <= n; i++){
		mul = mul * a;
		sum = sum + mul;
	}
	printf("總和=%f\n",sum);
	system("pause"); return(0);
}