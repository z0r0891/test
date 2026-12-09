#include "push_swap.h"

// <<<<<<< HEAD

// int main()
// {
// 	t_node *no;

// 	no = NULL;
// 	ft_lstadd_front(&no, new_node(877));
// 	ft_lstadd_front(&no, new_node(99));
// 	ft_lstadd_front(&no, new_node(0));
// 	ft_lstadd_front(&no, new_node(5));
// 	ft_lstadd_front(&no, new_node(5555));
// 	ft_lstadd_front(&no, new_node(565));
// 	ft_lstadd_front(&no, new_node(7));

// 	t_node *head = no;
// 	while (head)
// 	{
// 		printf("%d\n", head->value);
// 		head = head->next;
// 	}

// 	printf("\n\n\n\n");
// 	bubble_sort_list(&no);
// 	while (no)
// 	{
// 		printf("%d\n", no->value);
// 		no = no->next;
// 	}

// 	return 0;
// t_node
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
	(*lst)->size += 1;
}


int main()
{
	t_node *no;
	t_node *no1;

	no1 = NULL;
	no = NULL;
	ft_lstadd_front(&no1, ft_lstnew(877));
	ft_lstadd_front(&no1, ft_lstnew(99));
	ft_lstadd_front(&no1, ft_lstnew(0));
	ft_lstadd_front(&no, ft_lstnew(5));
	ft_lstadd_front(&no, ft_lstnew(5555));
	ft_lstadd_front(&no, ft_lstnew(565));
	ft_lstadd_front(&no, ft_lstnew(7));
	pa(&no, &no1);
	while (no != NULL)
	{
		printf("%d ", no->value);
		no = no->next;
	}

}
