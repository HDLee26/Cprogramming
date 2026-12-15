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