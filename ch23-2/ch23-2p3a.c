// 4바이트 16진수 리틀엔디안
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)

#include <stdio.h>

union ubox
{
	unsigned int rbuf;
	char mem[4];
};

int main(void)
{
	union ubox hex;

	fputs("16진수 정수를 입력하시오: ", stdout);
	scanf("%x", &hex.rbuf);

	// i == -1 이 되어야 종료하므로 size_t는 안됨.
	fputs("리틀엔디안\n", stdout);
	for (int i = 3; i >= 0; i--)
		printf("%d번째 바이트: %x \n", i+1, hex.mem[i]);

	// 더 좋은 방법
	fputs("메모리 순서: ", stdout);
	for (size_t i = 0; i < sizeof hex.mem; i++)
		printf("%02x ", (unsigned int)hex.mem[i]);
	putchar('\n');
	

	return 0;
}