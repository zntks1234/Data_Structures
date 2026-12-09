#include <stdio.h>
#include "sequentialSearch.h"

void sequentialSearch3(element a[], int begin, int end, element key){
	int i=begin;
	printf("\n%3d 검색 ->> ", key);
	while (i < end && a[i] < key) i++;
	if(i < end && a[i] == key) printf("%3d번째에 검색 성공!\n", (i-begin) + 1);
	else printf("%3d번째에 검색 실패! \n", (i-begin) + 1);
}
