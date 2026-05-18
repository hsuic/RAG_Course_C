#include <stdio.h>
#include <stdlib.h>
struct Matrix {
    union {
        struct {
            int _11, _12, _13;
            int	_21, _22, _23;
            int _31, _32, _33;
        };
        int m[3][3];
    };
};

void AddMatrix(struct Matrix *,struct Matrix,struct Matrix);
void MultiplyMatrix(struct Matrix *,struct Matrix ,struct Matrix );

int main(void)
{
	int i, j;
	struct Matrix A = {1,1,2,0, 3, 1,1,0,2};
	struct Matrix B = {3,1,1,0,-1,-1,1,2,1};
	struct Matrix C;
	struct Matrix D;
	AddMatrix(&C,A,B);
	MultiplyMatrix(&D,A,B);
	printf("A = \n");
	for( i = 0 ; i < 3 ; i++ ) {
		for( j = 0 ; j < 3 ; j++ ) 
			printf("%3d ",A.m[i][j]);
		printf("\n");
	}
	printf("B = \n");
	for( i = 0 ; i < 3 ; i++ ) {
		for( j = 0 ; j < 3 ; j++ ) 
			printf("%3d ",B.m[i][j]);
		printf("\n");
	}
	printf("C = A + B = \n");
	for( i = 0 ; i < 3 ; i++ ) {
		for( j = 0 ; j < 3 ; j++ ) 
			printf("%3d ",C.m[i][j]);
		printf("\n");
	}
	printf("D = A * B = \n");
	for( i = 0 ; i < 3 ; i++ ) {
		for( j = 0 ; j < 3 ; j++ ) 
			printf("%3d ",D.m[i][j]);
		printf("\n");
	}
	system("pause"); return(0);
}
// C = A + B
// 陣列 C 以傳指標的方式傳入
void AddMatrix(struct Matrix *C, struct Matrix A,struct Matrix B){ 
	C->_11 = A._11 + B._11;
	C->_12 = A._12 + B._12;
	C->_13 = A._13 + B._13;
	C->_21 = A._21 + B._21;
	C->_22 = A._22 + B._22;
	C->_23 = A._23 + B._23;
	C->_31 = A._31 + B._31;
	C->_32 = A._32 + B._32;
	C->_33 = A._33 + B._33;
}
// C = A * B
// 陣列 C 以傳指標的方式傳入
void MultiplyMatrix(struct Matrix *C, struct Matrix A,struct Matrix B){
	C->_11 = A._11*B._11 + A._12*B._21 + A._13*B._31;
	C->_12 = A._11*B._12 + A._12*B._22 + A._13*B._32;
	C->_13 = A._11*B._13 + A._12*B._23 + A._13*B._33;

	C->_21 = A._21*B._11 + A._22*B._21 + A._23*B._31;
	C->_22 = A._21*B._12 + A._22*B._22 + A._23*B._32;
	C->_23 = A._21*B._13 + A._22*B._23 + A._23*B._33;

	C->_31 = A._31*B._11 + A._32*B._21 + A._33*B._31;
	C->_32 = A._31*B._12 + A._32*B._22 + A._33*B._32;
	C->_33 = A._31*B._13 + A._32*B._23 + A._33*B._33;
}