#include "push_swap.h"
t_node	*ft_lstlast(t_node *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next)
		lst = lst->next;
	return (lst);
}
t_node	*ft_lstbeforelast(t_node *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next->next)
		lst = lst->next;
	return (lst);
}

void	rb(t_node **b){
	t_node *tmp;
	t_node *first;
	t_node *beforelst;
	first = *b;
	beforelst = ft_lstbeforelast(*b);
	tmp = ft_lstlast(*b);
	tmp->next = (*b)->next;
	tmp->prev = NULL;
	first->next = NULL;
	first->prev = beforelst;
	beforelst->next = first;
	*b = tmp;
}