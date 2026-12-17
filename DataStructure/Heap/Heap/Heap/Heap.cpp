#include "Heap.h"

Heap* Init(Heap* H, int Capacity)
{
	if (H == NULL)
	{
		return NULL;
	}
	H->capacity = Capacity;
	H->size = 0;
	H->arr = (DataType*)malloc(sizeof(DataType) * (Capacity + 1));
	return H;
}
void Insert(DataType x, Heap* H)
{
	if (H == NULL)
	{
		return;
	}
	if (H->size == H->capacity)
	{
		return;
	}
	int i = ++H->size;
	for (; i > 1 && x < H->arr[i / 2]; i >>= 1)
	{
		H->arr[i] = H->arr[i / 2];
	}
	H->arr[i] = x;
}
DataType DeleteMin(Heap* H)
{
	if (H == NULL)
	{
		return -1;
	}
	if (H->size == 0)
	{
		return -1;
	}
	int i = 1,child;
	DataType Min = H->arr[1], Last = H->arr[H->size--];
	for (; 2 * i <= H->size; i = child)
	{
		child = 2 * i;
		if (child + 1 <= H->size && H->arr[child] > H->arr[child + 1])
		{
			child++;
		}
		if (Last > H->arr[child])
			H->arr[i] = H->arr[child];
		else
			break;
	}
	H->arr[i] = Last;
	return Min;
}