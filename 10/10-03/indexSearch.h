#pragma once
#define INDEX_SIZE 3
typedef int element;
typedef struct {
	int index;
	element key;
} iTable;

iTable* makeIndexTable(element a[], int size);
void indexSearch(iTable indexTable[], element a[], int n, element key);
