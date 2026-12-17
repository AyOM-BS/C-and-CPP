#include "HashTable.h"

int FindPrime(HashTable HT)
{
	for (int i = HT.capicity;; i++)
	{
		int min = i;
		int flag = 1;
		for (int j = 2; j * j <= i; j++)
		{
			if (min % j == 0)
			{
				flag = 0;
			}
		}
		if (flag == 1)
		{
			return min;
		}
	}
}
int Hash(int val, HashTable HT)
{
	int result = val % FindPrime(HT);
	while (result >= HT.capicity)
	{
		result -= HT.capicity;
	}
	while (result < 0)
	{
		result += HT.capicity;
	}
	return result;
}
HashTable* Init(HashTable* HT)
{
	if (HT == NULL)
	{
		return NULL;
	}
	HT->capicity = cp;
	HT->arr = (int*)malloc(sizeof(int) * HT->capicity);
	for (int i = 0; i < HT->capicity; i++)
	{
		HT->arr[i] = 0;
	}
	HT->size = 0;
	return HT;
}
HashTable* Destroy(HashTable* HT)
{
	if (HT == NULL)
	{
		return NULL;
	}
	free(HT->arr);
	HT = NULL;
	return NULL;
}
int Find(int val, HashTable* HT)
{
	if (HT == NULL)
	{
		return -1;
	}
	int sub = Hash(val, *HT);
	int i = 1;
	while (HT->arr[sub] != val && HT->arr[sub] != 0 && i != HT->capicity)
	{
		sub = (sub + i) % HT->capicity;
		i++;
	}
	if (HT->arr[sub] == val)
		return sub;
	return -1;
}
HashTable* Insert(int val, HashTable* HT)
{
	if (HT == NULL)
	{
		return NULL;
	}
	if (HT->size == HT->capicity)
	{
		return HT;
	}
	int sub = Hash(val, *HT);
	int tmp = sub;
	int i = 1;
	while (HT->arr[sub] != val && HT->arr[sub] != 0 && i < HT->capicity)
	{
		sub = tmp;
		sub = (sub + i) % HT->capicity;
		i++;
	}
	if (HT->arr[sub] == val)
		return HT;
	HT->arr[sub] = val;
	HT->size++;
	return HT;
}