#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int iP, ix, iFactor, iSum;
	double iMul; /* 纗计㎝籔縩 */
	printf("块 2 计: "); 
	scanf("%d",&iP); 
	ix = 2; iFactor = 0; /* ix 眖 2 秨﹍, iFacotr  0 */
	iSum = 0; iMul = 1.0; /* 砞﹚计㎝ 0, 縩 1  */
	while( ix*ix < iP )
	{
		if( !(iP%ix) ) { /* ix 计 */
			if( iFactor == 0 ) printf("计Τ: %3d %3d ",ix,iP/ix); /*Θ癸计*/
			else printf(" %3d %3d ",ix,iP/ix); /* Θ癸计 */
			iFactor += 2; /* Ω―眔ㄢ计, ┮计 2 */

			iSum += ix + iP/ix; /* 璸衡计㎝ */
			iMul *= iP; /* 璸衡计縩, ix * iP/ix = iP */
		}
		ix++; /* ix 患糤 1 */
    }
	if( ix*ix == iP ) { /*秆∕ iP 单 ix*ix 拜肈 */
		if( iFactor == 0 ) printf("计Τ: %3d ",ix);	
		else printf(" %3d ",ix); /* 块计 */
		iFactor ++; /* iP=ix*ix 薄, 计Τ, 碞琌 ix */

		iSum += ix; /* 璸衡计㎝ */
		iMul *= ix; /* 璸衡计縩, ix * iP/ix = iP */
	}
	if( iFactor == 0 ) {
		printf("%d 琌借计\n",iP);
		printf("计㎝籔縩常琌: %4d\n",iP);
	}
	else{
		printf("\nΤ %d 计\n",iFactor);
		printf("计㎝ = %6d, 计縩 = %20.1f\n",iSum, iMul);
	}
    system("pause");
	return 0;
}