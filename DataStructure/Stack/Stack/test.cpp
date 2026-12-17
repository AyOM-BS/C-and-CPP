#include "Stack.h"
int main()
{
	S s;
	stack_init(&s);
	stack_push(&s, 1);
	stack_push(&s, 2);
	stack_push(&s, 3);
	stack_push(&s, 4);
	return 0;
}