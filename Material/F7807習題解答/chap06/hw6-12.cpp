#include <stdio.h> 
#include <stdlib.h> 
int main() { 
	int Pascal[20][31] = {0};
	int i, j, k, level, num;
    printf("請輸入層數(1~9): "); 
    scanf("%d", &level); 
	Pascal[0][level] = 1; // 設定第一層的 1
	for( i = 2 ; i <= level ; i++ ) {
		num = (i-1)*2 + 1; // 每一層要計算的個數
		for( j = 0 ; j < num ; j++ ) { 
			k = level-num/2 + j;
			Pascal[i-1][k] = Pascal[i-2][k-1] + Pascal[i-2][k+1];  // 以二維陣列的角度去看
		}
	}
	for( i = 0 ; i < level ; i++ ) {
		for( j = 0 ; j < i+level+1 ; j++ )	{
			if( Pascal[i][j] == 0 ) printf("   ");
			else printf("%3d",Pascal[i][j]);
		}
		printf("\n");
	}
    system("pause"); return(0);
} 