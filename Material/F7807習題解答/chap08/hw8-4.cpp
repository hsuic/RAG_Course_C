#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void  Alphabet(char *in){
	if( *in >= 65 && *in <= 90)  *in += 32; // 大寫變小寫
	else if( *in >= 97 && *in <= 122) *in -= 32; // 小寫變小寫
}
int main(void){
	char *pc, ch, cWord[100] = {'\0'};
	int i = 0, iLen;
	printf("輸入一段英文句子: ");
	while ( (ch = getchar()) != '\n') {
		cWord[i] = ch;
		i++; 
		if( i > 99 ) break; // 超過 cWord 能儲存的容量
    }
	iLen = i;
	pc = cWord; // pc 指向 cWord 的開頭
	for( i = 0 ; i < iLen ; i++ ) Alphabet( pc+i );
	printf("%s\n",pc);
	system("pause");return(0);
}