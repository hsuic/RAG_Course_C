#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	char ch;;
	printf("請輸入一個字元: ");
	ch = getchar(); /* 讀取輸入的字元 */ 
	if( ch >= 65 && ch <= 90 ) printf("你輸入的字母是 %c\n",ch+32); /* 大小寫ASCII 編碼差 32 */
	if( ch >= 97 && ch <= 122 ) printf("你輸入的字母是 %c\n",ch-32);
	if( ch < 65 || ch > 122 || (ch >= 91 && ch <= 96 )) printf("你輸入的不是英文字母\n");
	system("pause");
	return 0;
}
