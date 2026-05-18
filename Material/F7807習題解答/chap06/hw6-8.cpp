#include <stdio.h> 
#include <stdlib.h> 
int main()
{ 
    int num ,i ,j ,iBin ,iHex, ilen;
	char bin[60] = {'\0'}, hex[60] = {'\0'}; // 儲存計算得到的 2 進位與 16 進位的數值	
	char HexCode[16] = {'0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F'};
    printf("請輸入一數值: "); 
    scanf("%d", &num); 
	i = 0; j = 0; ilen = 0;
	for( iBin = num ; iBin >= 1 ; iBin = iBin/2 ) ilen++; // 計算轉換成 2進位後的長度
	for( iBin = num ; iBin >= 1 ; iBin = iBin/2 ) {
		bin[ilen-1] = HexCode[iBin%2]; //將除2的餘數放到 bin 字元陣列中
		ilen--; 
	}
	ilen = 0;
	for( iHex = num ; iHex >= 1 ;iHex = iHex/16 ) ilen++; // 計算轉換成16進位後的長度
	for( iHex = num ; iHex >= 1 ;iHex = iHex/16 ){
		hex[ilen-1] = HexCode[iHex%16];
		ilen--;
	}
	printf("%d的  2進位: %s\n",num,bin); 
	printf("%d的 16進位: %s\n",num,hex); 
    system("pause"); return(0);
} 