#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	int i,j,k;
	int A[3][3],B[3][3];
	int C[3][3]={0};  			// 皚 C 砞﹚ 0
	int D[3][3]={0};
	printf("叫ㄌ块A皚\n");
	for( i = 0 ; i < 3 ; i++ ) // 癹伴, 跑计 i ノㄓ北计
		for( j = 0 ; j < 3 ; j++ ) // ず癹伴, 跑计 j ノㄓ北︽计
			scanf("%d",&A[i][j]);
	printf("叫ㄌ块B皚\n");
	for( i = 0 ; i < 3 ; i++ ) // 癹伴, 跑计 i ノㄓ北计
		for( j = 0 ; j < 3 ; j++ ) // ず癹伴, 跑计 j ノㄓ北︽计
			scanf("%d",&B[i][j]);

	for( i = 0 ; i < 3 ; i++ ) // 癹伴, 跑计 i ノㄓ北计
		for( j = 0 ; j < 3 ; j++ ) // ず癹伴, 跑计 j ノㄓ北︽计
			C[i][j] = A[i][j] + B[i][j]; // 磅︽ C = A + B

	printf(" A + B = \n");
	for( i = 0 ; i < 3 ; i++ ) {
		for( j = 0 ; j < 3 ; j++ ) printf("%3d ",A[i][j] );
		if( i == 1 ) printf(" + ");
		else printf("   ");
		for( j = 0 ; j < 3 ; j++ ) printf("%3d ",B[i][j] );
		if( i == 1 ) printf(" = ");
		else printf("   ");
		for( j = 0 ; j < 3 ; j++ ) printf("%3d ",C[i][j] );
		printf("\n");
	}

	for( i = 0 ; i < 3 ; i++ ) // 癹伴, 跑计 i ノㄓ北计
		for( j = 0 ; j < 3 ; j++ ) // ず癹伴, 跑计 j ノㄓ北︽计
			for( k = 0 ; k < 3 ; k++ )  
				D[i][j] += A[i][k] * B[k][j]; // 磅︽ Cij = Aik * Bkj, for k = 0,1,2

	printf(" A * B = \n");
	for( i = 0 ; i < 3 ; i++ ) {
		for( j = 0 ; j < 3 ; j++ ) printf("%3d ",A[i][j] );
		if( i == 1 ) printf(" * ");
		else printf("   ");
		for( j = 0 ; j < 3 ; j++ ) printf("%3d ",B[i][j] );
		if( i == 1 ) printf(" = ");
		else printf("   ");
		for( j = 0 ; j < 3 ; j++ ) printf("%5d ",D[i][j] );
		printf("\n");
	}
	system("pause"); return 0;
}