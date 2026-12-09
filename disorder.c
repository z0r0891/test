#include "push_swap.h"
t_node	*ft_lstlast(t_node *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next)
		lst = lst->next;
	return (lst);
}
float comput_disorder(t_node *a)
{
		int mistakes = 0;
		int total_pairs = 0;
		int i = 0;
		int j;
		t_node *b;
		b = a;
		ft_lstlast(a);
		while (i < a->size)
		{
			j = i + 1;
			while (j < a->size)
			{
				total_pairs += 1;
				if(a->value > b->value)
					mistakes += 1;
				b = b->next;
				j++;
			}
			a = a->next;
			i++;
		}
		return mistakes / total_pairs;
}