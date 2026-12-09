#include <limits.h>
#include "push_swap.h"
int ft_atoi(char *s)
{
	int i;
	int signe;
	int result;
	i = 0;
	signe = 1;
	result = 0;
	while (s[i] == ' ' || (s[i] >= 9 && s[i] <= 13))
		i++;
	if(s[i] == '+' || s[i] == '-')
	{
		if(s[i] == '-')
			signe = -1;
	}
	i++;
	while (s[i] >= '0' && s[i] <= '9')
	{
		result = result * 10 + (s[i] - '0');
		i++;
	}
	return result * signe;
}
int parsing(int argc , char **argv)
{
	t_node *head;
	t_node *check;
	head = NULL;
	int i;
	int j;
	int k;
	if(argc > 1)
	{
		j = 0;
		while (j < argc)
		{
			i = 0;
			while (argv[j][i])
			{
				if(!((argv[j][i] >= '0' && argv[j][i] <= '9') && argv[j][i] == ' '))
				return 0;
				i++;
			}
			j++;
		}
		j = 0;
		while (j < argc)
		{
			i = 0;
			while (argv[j][i])
			{
				if (argv[j][i] != ' ')
					ft_lstadd_front(&head, ft_lstnew(ft_atoi(argv[j][i])));
					i++;
			}
			ft_lstadd_front(&head, ft_lstnew(ft_atoi(argv[j][i])));
			j++;
		}
		while (head)
		{
				if(!(INT_MIN <= head->value && head->value >= INT_MAX))
					return 0;
				head = head->next;
		}
		while (head)
		{
			check = head->next;
			while (check)
			{
					if(head->value == check->value)
						return 0;
					check = check->next;		
			}
			head = head->next;
		}
	}
}