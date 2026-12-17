#include "Spaly.h"

int main()
{
	tree* t = NULL;
	tree* min = NULL;
	tree* max = NULL;
	t = MakeEmpty(t);
	min = MakeEmpty(min);
	max = MakeEmpty(max);
	t = Insert(5, t);
	t = Insert(3, t);
	t = Insert(4, t);
	t = Insert(2, t);
	t = Insert(10, t);
	t = Delete(2, t);
	Print(t);
	t = MakeEmpty(t);
	min = MakeEmpty(min);
	max = MakeEmpty(max);
	return 0;
}