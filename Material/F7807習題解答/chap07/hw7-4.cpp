#include <stdio.h>
#include <stdlib.h>
int iPower(int, int);

int iPower(int x, int n){
	int k = 0;
	while( (x/n) != 0){
		k++;
		if( x%n != 0 ) return(0); // 不能整除
		x = x / n;
	}
	return(k);
}
int main(void){
	int iX = 0, iN = 0, iAns = 0;

	printf("請輸入x\n");
	scanf("%d",&iX);
	fflush(stdin);
	do {
		printf("請輸入n(必須大於1)\n");
		scanf("%d",&iN); fflush(stdin);
	} while( iN <= 1 );

	iAns = iPower(iX,iN);
	if( iAns ) printf(" %d = %d 的 %3d次方\n",iX,iN,iAns);
	else printf(" %d 不是 %d 的次方\n",iX,iN);
	system("pause"); return (0);
}