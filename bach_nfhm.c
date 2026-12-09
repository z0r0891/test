#include "push_swap.h"
t_node	*ft_lstnew(int content)
{
	t_node	*ptr;

	ptr = malloc(sizeof(t_node));
	if (!ptr)
		return (NULL);
	ptr->value = content;
	ptr->next = NULL;
	ptr->prev = NULL;
	return (ptr);
}
void	ft_lstadd_front(t_node **lst, t_node *new)
{
	if (!lst || !new)
		return ;
	new->next = *lst;
	if(*lst)
		new->next->prev = new;
	*lst = new;
}
int main()
{
	t_node *head;
	t_node *tmp;
	head = NULL;
	ft_lstadd_front(&head, ft_lstnew(12));
	ft_lstadd_front(&head, ft_lstnew(13));
	ft_lstadd_front(&head, ft_lstnew(14));
	tmp = head;
	while(tmp->next)
		tmp = tmp->next;
	while (tmp)
	{
		printf("%d ", tmp->value);
		tmp = tmp->prev;
	}
}