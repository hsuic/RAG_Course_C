#include <stdio.h>
#include <stdlib.h>
void Power(double, int, double *);	// Power 函式的原型宣告
void Factor(int, double *);		// Factor 函式的原型宣告
double dCos(double);		// dCos 函式的原型宣告
void Factor(int n,double *dRet) { // 計算 n!
	int i;
	double ret=1.0f;
	for( i = 1 ; i <= n ; i++ ) ret = ret * (double)i;
	*dRet=ret;
}
void Power(double x, int n, double *dRet) { // 計算 x^n
	int i;
	double ret=1.0f;
	for( i = 1 ; i <= n ; i++ ) ret = ret * x;
	*dRet=ret;
}
double dCos(double angle) {
	int i, Sign=-1; // 後續使用 Sign = -Sign 可讓 Sign 在 +1 與 -1 之間切換
	double ret=1.0, dP, dF;
	for( i = 2; i <= 16 ; i+=2 ) { // 每次累加 2, 此處僅計算前 8 項的合
		Power(angle, i, &dP);
		Factor(i, &dF);
		ret += (double)Sign * dP/dF; //計算 cos 的逼近值
		Sign = -Sign; 
	}
	return(ret);
}
int main(void)
{
	printf("Cos(30) = %f\n",dCos(3.1415926/6.0));
    system("pause"); return(0);
}