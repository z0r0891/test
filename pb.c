#include "push_swap.h" 
void	pa(t_node **a, t_node **b){
		t_node *tmp;
		tmp = (*a);	
	tmp->next = *b;
	*b = tmp;
}