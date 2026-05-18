#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	FILE *pfile; // 宣告指向檔案的結構指標
	char ch;	  // 存放讀取的字元
	int  iA, iE, iI, iO, iU; // 儲存各母音的次數
	if( (pfile = fopen("story.txt","r")) == NULL ) {  // 判斷檔案是否開啟失敗
		printf("story.txt 檔案無法開啟"); system("pause"); return(0); 
	}
	iA = iE = iI = iO = iU = 0;
	while(!feof(pfile) ) {	// 判斷是否讀到檔案尾
		ch = fgetc(pfile);	// 讀取一個字元
		if( ch == 'A' || ch == 'a' ) iA++;	// 讀到母音 a
		else if( ch == 'E' || ch == 'e' ) iE++; // 讀到母音 e
		else if( ch == 'I' || ch == 'i' ) iI++; // 讀到母音 i
		else if( ch == 'O' || ch == 'o' ) iO++; // 讀到母音 o
		else if( ch == 'U' || ch == 'u' ) iU++; // 讀到母音 u
	}
	printf("母音 a 共出現 %3d 次\n",iA);
	printf("母音 e 共出現 %3d 次\n",iE);
	printf("母音 i 共出現 %3d 次\n",iI);
	printf("母音 o 共出現 %3d 次\n",iO);
	printf("母音 u 共出現 %3d 次\n",iU);
	fclose(pfile); // 關閉檔案
	system("pause"); return(0);
}