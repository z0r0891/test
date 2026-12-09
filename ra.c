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

void	ra(t_node **a){
	t_node *tmp;
	t_node *first;
	t_node *beforelst;
	first = *a;
	beforelst = ft_lstbeforelast(*a);
	tmp = ft_lstlast(*a);
	tmp->next = (*a)->next;
	tmp->prev = NULL;
	first->next = NULL;
	first->prev = beforelst;
	beforelst->next = first;
	*a = tmp;
}
