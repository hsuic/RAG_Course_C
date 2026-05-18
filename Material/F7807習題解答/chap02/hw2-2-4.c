#include <stdio.h>
#include <stdlib.h>
#define DEGREE 1.8
#define DEGREE_VALUE 32

int main(void)
{
    float fFdegree,fCdegree;
	printf("叫拜惠璶地ん碭锣传Θ尼ん放? ");
	scanf("%f",&fFdegree);
	printf("地ん放%1.1f 尼ん放 %1.1f\n",fFdegree,(fFdegree-DEGREE_VALUE)/DEGREE);
	printf("叫拜惠璶尼ん碭锣传Θ地ん放? ");
	scanf("%f",&fCdegree);
	printf("尼ん放%1.1f 地ん放 %1.1f\n",fCdegree,fCdegree*DEGREE+DEGREE_VALUE);
	
	system("pause");
	return(0);
}