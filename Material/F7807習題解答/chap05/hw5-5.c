#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	/* i10: 100 分人數, i9：90～90分人數，其他依此類推 */
	int i10, i9, i8, i7, i6, i5; 
	int iScore, iNum; /* 接受輸入的成績與學生總數 */
	float fTotal, fAve;
	i10 = i9 = i8 = i7 = i6 = i5 = 0;
	iNum = 0; fTotal = fAve = 0.0f;
	printf("輸入國語成績(999表示結束): "); 
	scanf("%d",&iScore); 
	while( iScore != 999 )
	{
		if( iScore >= 0 && iScore <= 100 ) { /* 輸入正確 */
			switch (iScore/10) { /* 0<= iScore <= 100 -> 0 <= iScore/10 <= 10 */
				case 10:
					i10++; break;
				case 9:
					i9++; break;
				case 8:
					i8++; break;
				case 7:
					i7++; break;
				case 6:
					i6++; break;
				default: /* 59分以下的 */
					i5++; 
			}
			iNum++; /* 人數加 1 */
			fTotal += iScore; /* 累積總分 */
		}
		else printf("輸入國語成績錯誤，請重新輸入\n"); /* 輸入錯誤，要求重新輸入 */
		printf("輸入國語成績(999表示結束): "); 
		scanf("%d",&iScore); 
    }
	fAve = fTotal / iNum; /* 計算平均 */
	printf("  100分共有 %4d 位同學\n",i10);
	printf("99~90分共有 %4d 位同學\n",i9);
	printf("89~80分共有 %4d 位同學\n",i8);
	printf("79~70分共有 %4d 位同學\n",i7);
	printf("69~60分共有 %4d 位同學\n",i6);
	printf("59~~0分共有 %4d 位同學\n",i5);
	printf("共有 %3d 筆成績, 總成績: %6.0f, 平均成績 %6.2f\n",iNum, fTotal, fAve);
    system("pause");
	return 0;
}