#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	FILE *pfile;	// 宣告指向檔案的結構指標
	char ch;		// 存放讀取的字元
	int  iAtoZ[26]={0};	// 儲存各字母的次數
	int	 i;
	if( (pfile = fopen("story.txt","r")) == NULL ) {  // 判斷檔案是否開啟失敗
		printf("story.txt 檔案無法開啟"); system("pause"); return(0); 
	}
	while(!feof(pfile) ) {	// 判斷是否讀到檔案尾
		ch = fgetc(pfile);	// 讀取一個字元
		// 將英文字母的 ASCII 編碼轉成 iAtoZ 陣列的索引值
		if( ch >= 'A' && ch <= 'Z' )  iAtoZ[ch-'A']++;// 大寫英文字母
		else if( ch >= 'a' && ch <= 'z' )  iAtoZ[ch-'a']++;// 小寫英文字母
	}
	for( i = 0 ; i < 26 ; i++ ) 
		printf("字母 %c或%c 共出現 %3d 次\n", 'A'+i, 'a'+i, iAtoZ[i]);
	fclose(pfile); // 關閉檔案
	system("pause"); return(0);
}