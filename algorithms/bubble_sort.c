#include "../push_swap.h"
static void sa(t_node *a)
{
	int	tmp;

	if (!a || !a->next)
		return ;
	tmp = a->value;
	a->value = a->next->value;
	a->next->value = tmp;
}
void	*print_linked_list(t_node *list)
{
	t_node	*curr;

	curr = list;
	while (curr)
	{
		printf("%d -> ", curr->value);
		curr = curr->next;
	}
	return (NULL);
}
void	bubble_sort_list(t_node **list)
{
	int		tmp;
	int		swapped;
	t_node	*curr;

	if (!list || !*list || !(*list)->next)
		return ;
	swapped = 1;
	while (swapped == 1)
	{
		swapped = 0;
		curr = *list;
		while (curr->next)
		{
			printf("\nCurrent list:");
			print_linked_list(*list);
			if (curr->value > curr->next->value)
			{
				tmp = curr->value;
				curr->value = curr->next->value;
				curr->next->value = tmp;
				swapped = 1;
			}
			curr = curr->next;
		}
	}
}
static void	ra(t_node **a)
{
	t_node	*first;
	t_node	*last;

	if (!a || !*a || !(*a)->next)
		return ;
	first = *a;
	*a = first->next;
	first->next = NULL;
	last = *a;
	while (last->next)
		last = last->next;
	last->next = first;
}
// sa() Swap the first two elements at the top of stack a
// bubble_sort_operations 

void	bubble_sort_operations(t_node **list)
{
	int		i;
	int		size;
	t_node	*curr;

	if (!list || !*list || !(*list)->next)
		return ;
	size = 0;
	curr = *list;
	while (curr)
	{
		size++;
		curr = curr->next;
	}
	i = 0;
	while (i < size - 1)
	{
		curr = *list;
		if (curr->value > curr->next->value)
			sa(*list);
		ra(list);
		i++;
	}
}
int	main(void)
{
	t_node	*a;
	t_node	*head;

	a = NULL;

	ft_lstadd_front(&a, new_node(9));
	ft_lstadd_front(&a, new_node(11));
	ft_lstadd_front(&a, new_node(13));
	ft_lstadd_front(&a, new_node(5));
	ft_lstadd_front(&a, new_node(2));

	printf("Before sorting:\n");
	print_linked_list(a);

	bubble_sort_operations(&a);

	printf("\n\nAfter sorting:\n");
	print_linked_list(a);
	printf("\n");

	head = a;
	while (head)
	{
		t_node *next = head->next;
		free(head);
		head = next;
	}
	return (0);
}
// t : "22 33 44 55" --simple 99 77