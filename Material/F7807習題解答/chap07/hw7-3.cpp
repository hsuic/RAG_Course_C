#include <stdio.h>
#include <stdlib.h>

int    iAfunction(int); //函式原型宣告
float  fBfunction(int);
double dCfunction(double, int);

double Power(double, int);	// Power 函式的原型宣告
double Factor(int);		// Factor 函式的原型宣告

double Factor(int n) { // 計算 n!
	int i;
	double ret = 1.0f;
	for( i = 1 ; i <= n ; i++ ) ret = ret * (double)i;
	return(ret);
}

double Power(double x, int n) { // 計算 x^n
	int i;
	double ret=1.0f;
	for( i = 1 ; i <= n ; i++ ) ret = ret * x;
	return(ret);
}

int iAfunction(int n){
	int iSum = 0;
	while( n >= 1 ){
		iSum += 2 * ((2 * n) - 1);
		n--;
	}
	return iSum;
}
float fBfunction(int n){		
	float fSum = 1.0f;
	while( n >= 2 ){
		fSum *= 1 + Power(-1.0, (n + 1)) * (n - 1) / n;
		n--;
	}
	return fSum;
}

double dCfunction(double x, int n){
	double dSum = 0, d = 0.0;
	int i, sign = -1;
	double tx, ty;
	if( n == 0 ) return(x);
	else{
		dSum = x;
		for( i = 1 ; i <= n ; i++ ) {
			tx = Power(x,2*i+1); ty = (double)Factor(2*i+1);
			dSum += sign* Power(x,2*i+1)/(double)Factor(2*i+1);
			sign = -sign; // 正負號交換
		}
	}
	return dSum;
}

int main(void){
	int iChoice = 0;
	int iN = 0, iFlag = 1;	
	double dX = 0;
	do {
		printf("\n----------------------------------------------------\n");
		printf("1:2+6+10+....+(2*N-1)\n");
		printf("2:(1-1/2)*(1+2/3)*(1-3/4)*...*(1+(-1)^(n+1)*(n-1)/n)\n");
		printf("3:x-x^3/3!+x^5/5!-x^7/7!+...+(-1)^n*x^(2n+1)/(2n+1)!\n");
		printf("請按1、2、3來選擇要用哪道公式(其他數字結束程式) : ");
		scanf("%d",&iChoice);
	
		if( iChoice == 1 ){
			printf("請輸入項數(必須是整數)\n");
			scanf("%d",&iN);
			printf("2+6+10+....+(2*%2d-1)*2 = 2+6+...+%3d = %10d\n",iN,2*(2*iN-1),iAfunction(iN));
		}
		else if( iChoice == 2 ){
			printf("請輸入項數(必須是整數)\n");
			scanf("%d",&iN);
			printf("(1-1/2)*(1+2/3)*...*(1+(-1)^(%2d+1)*(%2d-1)/%2d) =  %10f\n", iN,iN,iN,fBfunction(iN));
		}
		else if( iChoice == 3 ){
			printf("請輸入項數(必須是整數)\n");
			scanf("%d",&iN); 
			printf("請輸入底數(必須是浮點數)\n");
			scanf("%lf",&dX);
			printf("x = %1.7f\n",dX);
			printf("  x-x^3/3!+...+(-1)^%d*x^(2*%d+1)/(2*%d+1)! \n= x-x^3/3!+...+(-1)^%d*x^(%d)/%d! =  %1.8f\n",
					iN,iN,iN,iN,2*iN+1,2*iN+1,dCfunction(dX, iN));
		}
		else{
			printf("程式停止值");	iFlag = 0; break;
		}
		fflush(stdin);
	} while( iFlag );

	system("pause"); return(0);
}