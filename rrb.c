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
void	rra(t_node **b){
	t_node *tmp;
	t_node *bef;
	tmp = ft_lstlast(*b);
	bef = ft_lstbeforelast(*b);
	(*b)->prev = tmp;
	tmp->next = (*b);
	tmp->prev = NULL;
	bef->next = NULL;
	(*b) = tmp;

}