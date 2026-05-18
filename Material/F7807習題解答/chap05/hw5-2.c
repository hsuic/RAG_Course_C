#include <stdio.h>
#include <stdlib.h>
#include <time.h> /* for time 函式 */
int main(void)
{
	int a,b,c,min;
	float t;
	srand((unsigned)time(NULL)); // 設定亂數產生的起點, 執行一次即可
	t = (float)rand()/RAND_MAX; /* 0 <= t <= 1 */
	a = (int)(t*900 + 100); /* 變成 100 到 1000 之間的數值 */

	t = (float)rand()/RAND_MAX; /* 0 <= t <= 1 */
	b = (int)(t*900 + 100); /* 變成 100 到 1000 之間的數值 */

	t = (float)rand()/RAND_MAX; /* 0 <= t <= 1 */
	c = (int)(t*900 + 100); /* 變成 100 到 1000 之間的數值 */
	printf("a=%3d, b=%3d c=%3d\n",a,b,c);
	min = a < b ? a : b;
	min = min < c ? min : c ;
	printf("最小數為: %d\n",min);
    system("pause");
	return 0;
}