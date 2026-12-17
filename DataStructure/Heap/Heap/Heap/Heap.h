 #pragma once
#include <stdio.h>
#include <stdlib.h>

#define DataType int
typedef struct Heap
{
	int capacity;
	int size;
	DataType* arr;
}Heap;

//下面三个函数都不需要指针，这里写指针只是因为->好看一点
Heap* Init(Heap* H, int Capacity);
void Insert(DataType x, Heap* H);
DataType DeleteMin(Heap* H);