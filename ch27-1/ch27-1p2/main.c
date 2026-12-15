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