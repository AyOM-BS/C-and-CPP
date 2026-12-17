#pragma once
#include <stdio.h>
#include <stdlib.h>

#define DataType int

typedef struct LeftHeap
{
	struct LeftHeap* left;
	struct LeftHeap* right;
	DataType val;
	int npl;
}LeftHeap;

LeftHeap* Init(LeftHeap* LH);
int NPL(LeftHeap* LH);
int Check(LeftHeap* LH);
LeftHeap* Update(LeftHeap* LH);
LeftHeap* Insert(LeftHeap* LH, DataType val);
DataType DeleteMin(LeftHeap** LH);
LeftHeap* Merge1(LeftHeap* LH1, LeftHeap* LH2);
LeftHeap* Merge(LeftHeap* LH1, LeftHeap* LH2);