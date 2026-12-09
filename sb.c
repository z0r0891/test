#include "push_swap.h"
void	sb(t_node **b){
	t_node *node1;
	t_node *node2;
	node1 = *b;
	node2 = (*b)->next;
	node1->next = node2->next;
	node2->next = node1;
	node1->prev = node2;
	node2->prev = NULL;
	*b = node2;
	if (node1->next)
		node1->next->prev = node1;
}