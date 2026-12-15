// 정수 한 개를 입력 받아 지정된 수식(함수)을 실행하는 프로그램
#include "mylib.h"

int main(void)
{
	int x;
	double y;

	x = input();
	y = fx(x);
	print(y);

	return 0;
}
