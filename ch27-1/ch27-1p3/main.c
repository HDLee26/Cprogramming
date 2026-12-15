// 3명의 정보를 입력 받고 사전에서 가장 앞에 나오는 사람을 구하는 프로그램
#include <stdio.h>
#include "mylib.h"

int main(void)
{
	Student stds[NUM]; // 이름, 성적
	size_t firstIdx;

	get_data(stds, NUM);
	firstIdx = get_first(stds, NUM);
	printf("제일 앞에 나오는 이름은 %s, 점수는 %d \n",
		stds[firstIdx].name, stds[firstIdx].score);

	return 0;
}