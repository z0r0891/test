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
void	rra(t_node **a){
	t_node *tmp;
	t_node *bef;
	tmp = ft_lstlast(*a);
	bef = ft_lstbeforelast(*a);
	(*a)->prev = tmp;
	tmp->next = (*a);
	tmp->prev = NULL;
	bef->next = NULL;
	(*a) = tmp;

}