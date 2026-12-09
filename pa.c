
#include "push_swap.h" 
void	pa(t_node **a, t_node **b){
		t_node *tmp;
		tmp = (*b);	
	tmp->next = *a;
	*a = tmp;
}