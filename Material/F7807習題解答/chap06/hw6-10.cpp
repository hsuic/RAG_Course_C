#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int iP, ix, iFactor,n;
	printf("輸入一個大於 1 的正整數 : "); scanf("%d",&n); 
	for( iP = 2; iP <= n; iP++) { /* ix 從 2 開始, iFacotr 為 0 */
		iFactor = 0;
		for( ix = 2; ix*ix <= iP && iFactor == 0; ix++ )
			if( !(iP%ix) ) iFactor = 1; /* 發現因數, 設定 iFactor 內容為 1 即可 */
		if( iFactor == 0 ) printf("%d ",iP);
	}
    system("pause"); return(0);
}