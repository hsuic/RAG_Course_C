#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	char ch; int ix = 0;
	printf("輸入一個整數:"); scanf("%d", &ix);
	fflush(stdin); // 清除輸入緩衝區的內容, 在Microsoft Visual Studio community 2015沒用
	printf("輸入一個字元:"); 
	ch = getchar();
	// 解決方法, fflush(stdio)可刪除, 也不要用getchar(), 改用scanf(" %c", &ch); ,注意%c前空依空白格, scanf會忽略前端的空白格
	printf("ch = %d, ix = %d\n", ch, ix);
	system("pause");

	int num;
	printf("請輸入一個整數: ");
	scanf("%d", &num);
	printf("請輸入一個字元: ");
	scanf(" %c", &ch);
	printf("num=%d, ascii of ch=%d\n", num, ch);

	system("pause");
	return(0);
}