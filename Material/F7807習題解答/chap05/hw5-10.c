#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int iChoice, iTotal;
	float fBill;
	iTotal = 0; fBill = 0.0f;
	printf("輸入用電的種類 1(家庭用電) 2(工業用電) 3(營業用電): ");
	scanf("%d",&iChoice);
	printf("請輸入使用的電量: ");
	scanf("%d",&iTotal);
	switch(iChoice) { 
		case 1: /* 100度以下，每度 2.4 元；101~300度，每度3.4元；301度(含)以上每度4.4元 */
			if( iTotal >  300 ) fBill = 100 * 2.4f + 200 * 3.4f + (iTotal-300)*4.4f;
			else if ( iTotal > 100 ) fBill = 100 * 2.4f + (iTotal-100) * 3.4f;
			else fBill = iTotal * 2.4f;
			break;
		case 2: /* 基本費為每一契約馬力 150 元，實際用電費每度 2.1 元 */
			fBill = 150 + iTotal * 2.1f;
			break;
		case 3: /* 0~300度，每度 6 元；301度(含)以上每度 6.8 元 */
			if( iTotal >  300 ) fBill = 300 * 6.0f + (iTotal-300)*6.8f;
			else fBill = iTotal * 6.0f;
			break;
		default:
			printf("選擇錯誤\n");
	}
	printf("應該繳交的電費總共: %6.0f\n",fBill);
    system("pause");
	return 0;
}