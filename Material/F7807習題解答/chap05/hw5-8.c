#include <stdio.h>
#include <stdlib.h>

int IsPrime(int iP)
{
	int ix, iFactor;
	ix = 2; iFactor = 0; /* ix 眖 2 秨﹍, iFacotr  0 */
	while( (ix*ix <= iP) && (iFactor == 0) ) /* 计计耞 */
	{
		if( !(iP%ix) ) iFactor=1; /* 祇瞷计, 砞﹚ iFactor ず甧 1  */
		ix++; /* ix 患糤 1 */
	}
	if( iFactor == 0 ) return(1);  /* 借计 */
	else return(0); /* ぃ琌借计 */
}
int main(void)
{
	int iP, iNum;
	iNum = 0; /* 癘魁ヘ玡借计计 */
	iP = 2;   /* 眖 2 秨﹍代喷琌借计礛ㄌ患糤 10000 */
	printf("2  10000 ぇ丁借计Τ:\n");
	while( iP <= 10000 ) {
		if( IsPrime(iP) ) { /* 硂计琌借计 */
			printf("%4d ",iP);
			iNum++; /* 借计计 1 */
			if( iNum%15 == 0 ) printf("\n"); /* – 8 借计传︽ */
		}
		iP++; /* iP ず甧患糤 */
	}
	printf("\n");
    system("pause");
	return 0;
}