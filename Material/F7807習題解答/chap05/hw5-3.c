#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	char ch;
	int iLower, iUpper, iSpace, iDigit;
	iLower = iUpper = iSpace = iDigit = 0;
	printf("块琿璣ゅ,  # 挡Ю\n");
	while ( (ch = getchar()) != '#')	
	{
		if( ch >= 97 && ch <= 122 ) iLower++;	/* 糶ダ, 璸计 1 */
		else if( ch >= 65 && ch <= 90 ) iUpper++;	/* 糶ダ, 璸计 1 */
		else if( ch >= 48 && ch <= 57 ) iDigit++;	/* 计じ */
		else if( ch == 32 ) iSpace++;	/* フじ */
    }
	printf("糶璣ゅダΤ: %4d \n",iLower);
	printf("糶璣ゅダΤ: %4d \n",iUpper);
	printf("    フじΤ: %4d \n",iSpace);
	printf("    计じΤ: %4d \n",iDigit);
    system("pause");
	return 0;
}