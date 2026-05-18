#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define  FileName "Prog10-19.c"
int main(void)
{
	FILE *pfile;		// 宣告指向檔案的結構指標
	char cBuf[80];		// 存放讀取的字元
	int  iHdr, iCmt, iRet; //紀錄 標頭檔、註解與 return 出現的次數
	if( (pfile = fopen(FileName,"r")) == NULL ) {  // 判斷檔案是否開啟失敗
		printf("%s 檔案無法開啟", FileName); system("pause"); return(0); 
	}
	iHdr = iCmt = iRet = 0;
	while(!feof(pfile) ) {	// 判斷是否讀到檔案尾
		if( fscanf(pfile, "%s", cBuf) == EOF ) break; // 讀到檔案尾巴
		if( cBuf[0] == '#' ) { // 判斷第一個字元是否為 ＃
			if( strncmp(cBuf, "#include", 8) == 0 ) iHdr++;
		}
		else if( cBuf[0] == '/' ) { // 判斷第一個字元是否為 /
			if( cBuf[1] == '/' ) iCmt++;
		}
		else if( cBuf[0] == 'r' ) { // 判斷第一個字元是否為 r
			if( strncmp(cBuf, "return", 6 ) == 0 ) iRet++;
		}
	}
	printf("%s 程式檔共載入 %2d 個標頭檔\n",FileName, iHdr);
	printf("包含 %2d 個註解與 %2d 個 return \n",iCmt, iRet);
	fclose(pfile); // 關閉檔案
	system("pause"); return(0);
}