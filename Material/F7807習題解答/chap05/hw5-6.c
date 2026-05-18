#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main(void)
{
	/* i10: 100 分人數, i9：90～90分人數，其他依此類推 */
	int i10, i9, i8, i7, i6, i5; 
	int iScore, iNum; /* 接受輸入的成績與學生總數 */
	float fTotal, fAve;
	i10 = i9 = i8 = i7 = i6 = i5 = 0;
	iNum = 1; fTotal = fAve = 0.0f;
	srand((unsigned)time(NULL)); // 設定亂數產生的起點, 執行一次即可
	while( iNum <= 500 ) /* 產生 500 為學生的成績 */
	{
		iScore = rand()%101; 
		if( iScore == 100 ) i10++;
		else if( iScore >= 90 ) i9++;
		else if( iScore >= 80 ) i8++;
		else if( iScore >= 70 ) i7++;
		else if( iScore >= 60 ) i6++;
		else i5++;
		iNum++; /* 人數加 1 */
		fTotal += iScore; /* 累積總分 */
    }
	iNum--; /* 迴圈結束，iNum 內容為 501 */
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