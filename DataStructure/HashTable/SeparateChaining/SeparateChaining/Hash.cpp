#include "Hash.h"

int FindPrime(HashTable HT)
{
	int val = HT.capacity;
	int min = val;
	while (1)
	{
		int flag = 1;
		for (int i = 2; i * i <= min; i++)
		{
			if (min % i == 0)
			{
				flag = 0;
				break;
			}
		}
		if (flag == 1)
		{
			return min;
		}
		min++;
	}
}
int Hash(int val, HashTable HT)
{
	int mod = FindPrime(HT);
	return val % mod >= cp ? val % mod - cp : val % mod;
}
HashTable* Init(HashTable* HT)
{
	if (HT == NULL)
	{
		return NULL;
	}
	HT->capacity = cp;
	HT->heads = (List*)malloc(sizeof(List) * cp);
	List* cur = HT->heads;
	for (int i = 0; i < cp; i++)
	{
		cur->val = 0;
		cur->next = NULL;
		cur++;
	}
	return HT;
}
HashTable* Destroy(HashTable* HT)
{
	if (HT == NULL)
	{
		return NULL;
	}
	for (int i = 0; i < HT->capacity; i++)
	{
		List* cur = HT->heads[i].next;
		while (cur != NULL)
		{
			List* next = cur->next;
			free(cur);
			cur = next;
		}
	}
	free(HT->heads);
	HT->heads = NULL;
	HT->capacity = 0;
	return HT;
}
List* Find(int val, HashTable* HT)
{
	if (HT == NULL)
	{
		return NULL;
	}
	int sub = Hash(val, *HT);
	List* cur = HT->heads[sub].next;
	while (cur != NULL && cur->val != val)
	{
		cur = cur->next;
	}
	return cur;
}
HashTable* Insert(int val, HashTable* HT)
{
	if (Find(val, HT) != NULL)
	{
		return HT;
	}
	int sub = Hash(val, *HT);
	List* cur = &HT->heads[sub];
	while (cur->next != NULL)
	{
		cur = cur->next;
	}
	List* node = (List*)malloc(sizeof(List));
	node->val = val;
	node->next = NULL;
	cur->next = node;
	return HT;
}
HashTable* Delete(int val, HashTable* HT)
{
	List* pre = NULL;
	List* cur = NULL;
	int sub = Hash(val, *HT);
	cur = HT->heads[sub].next;
	pre = &HT->heads[sub];
	while (cur != NULL && cur->val != val)
	{
		pre = cur;
		cur = cur->next;
	}
	if (cur == NULL)
	{
		return HT;
	}
	List* next = cur->next;
	free(cur);
	pre->next = next;
	return HT;
}