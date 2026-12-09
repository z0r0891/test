#include "push_swap.h"
void	sa(t_node **a)
{
	t_node *node1;
	t_node *node2;
	node1 = *a;
	node2 = (*a)->next;
	node1->next = node2->next;
	node2->next = node1;
	node1->prev = node2;
	node2->prev = NULL;
	*a = node2;
	if (node1->next)
		node1->next->prev = node1;
}