#include <stdio.h>
#include "indexSearch.h"
#include "sequentialSearch.h"

iTable* makeIndexTable(element a[], int size){
	static iTable indexTable[INDEX_SIZE];
	int step = size / INDEX_SIZE;
	if (size % INDEX_SIZE > 0) step++;

	for (int i = 0; i < INDEX_SIZE; i++){
		int index = i * step;
		if (index < size){
			indexTable[i].index = index;
			indexTable[i].key = a[index];
		} else {
			indexTable[i].index = size;
		}
	}
	return indexTable;
}

void indexSearch(iTable indexTable[], element a[], int n, element key){
	if (n <= 0 || key < a[0] || key > a[n - 1]){
		printf("\n찾는 키가 없습니다. 검색 실패!\n");
		return;
	}

	int i = 0;
	while (i + 1 < INDEX_SIZE && indexTable[i + 1].index < n &&
	       indexTable[i + 1].key <= key){
		i++;
	}

	int begin = indexTable[i].index;
	int end = i + 1 < INDEX_SIZE ? indexTable[i + 1].index : n;
	sequentialSearch3(a, begin, end, key);
}
