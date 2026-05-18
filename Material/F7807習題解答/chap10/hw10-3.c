#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <io.h>
#include <fcntl.h>
int main(void)
{
	int ifd, ilen;
	char cBuf[80]; // 用於讀取資料
	char ch;		// 存放讀取的字元
	int  iAtoZ[26]={0};	// 儲存各字母的次數
	int	 i;
	ifd = open("story.txt", O_RDONLY); //唯讀方式開啟
	if( ifd == -1 ) {
		printf("story.txt 檔案無法開啟"); system("pause"); return(0); 
	} //開啟 story.txt
	while( !eof(ifd) ) {	// 判斷是否讀到檔案尾
		ilen = read(ifd, cBuf, 16); // 一次最多讀取 16 個位元組
		for( i = 0 ; i < 16 ; i++ )  {
			ch = cBuf[i];
			if( ch >= 'A' && ch <= 'Z' )  iAtoZ[ch-'A']++;// 大寫英文字母
			else if( ch >= 'a' && ch <= 'z' )  iAtoZ[ch-'a']++;// 小寫英文字母
		}
	}
	for( i = 0 ; i < 26 ; i++ ) 
		printf("字母 %c或%c 共出現 %3d 次\n", 'A'+i, 'a'+i, iAtoZ[i]);
	close(ifd); // 關閉檔案
	system("pause"); return(0);
}