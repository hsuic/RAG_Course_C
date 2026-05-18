#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int n = 0, m = 0, iSize; // iSize 為 TTable 所取得的儲存整數的個數
	int *TTable = NULL;
	int i, j;
	iSize = 0;
	do {
		printf("輸入N*M乘法表的N與M，中間用空白間隔(輸入都為1時程式結束): ");
		scanf("%d %d",&n,&m);
		if( n*m > iSize ) { // 若空間不足就配置成 n*m 
			if( TTable != NULL ) free(TTable); // 先釋放之前取得的資源
			iSize = n*m;
			TTable=(int *)malloc(sizeof(int)*iSize);
		}
		for(i = 1; i <= n; i++){
			for(j = 1; j <= m; j++)
				*(TTable + m*(i-1) + j - 1) = i*j;
		}
		printf("  * ");
		for( j = 1 ; j <= m ; j++) printf("%3d ",j);
		printf("\n");
		for( i = 0 ; i < n ; i++){
			printf("%3d ",i+1);
			for( j = 0 ; j < m ; j++ )
				printf("%3d ", *(TTable + m*i + j));
			printf("\n");
		}
	} while( n != 1 || m != 1 );
	if( TTable != NULL ) free(TTable); // 釋放取得的資源
	system("pause");return(0);
}