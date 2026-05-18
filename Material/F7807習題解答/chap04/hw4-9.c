#include <stdio.h>
#include <stdlib.h>
int Sum(int n)
{
	int ix = 1; 
	int iTotal = 0; /* 璸衡羆㎝, ﹍ 0 */
	while( ix <= n ) /* ix 眖 1 患糤 n */
	{
		iTotal = iTotal + ix;
		ix++; /* ix = ix + 1 */
	}
	return(iTotal); /* 肚羆挡狦 */
}
int main(void)
{
	int ix;
	ix = Sum(100);   printf("1+2+.....+100 = %11d\n",ix); /* ㊣ Sum ㄧΑ,  100 ま计 */
	ix = Sum(1000);  printf("1+2+....+1000 = %11d\n",ix); /* ㊣ Sum ㄧΑ,  1000 ま计 */ 
	ix = Sum(10000); printf("1+2+...+10000 = %11d\n",ix); /* ㊣ Sum ㄧΑ,  10000 ま计 */ 
	ix = Sum(50000); printf("1+2+..+500000 = %11d\n",ix); /* ㊣ Sum ㄧΑ,  50000 ま计 */ 
	system("pause");
	return 0;
}
