// 두 개의 정수를 입력 받아 더 큰 정수를 출력하는 프로그램
#include "mylib.h"

int main(void)
{
	int n1, n2, big;
	n1 = input();
	n2 = input();
	big = bigger(n1, n2);
	print(big);

	return 0;
}
