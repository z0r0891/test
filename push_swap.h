#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H


#include  <unistd.h>

# include <stdio.h>
# include <stdlib.h>

typedef struct s_node
{

    int				value;
	int				size;
	struct s_node 	*prev;
    struct s_node   *next;
}   t_node;



void	sa(t_node **a); 				// ### sa => a = {2,1,3,4,5}
void	sb(t_node **b); 				// ### sb => b = {7,6,8,9,0}
void	ss(t_node **a, t_node **b); 	// ### ss => b = {7,6,8,9,0} && a = {2,1,3,4,5}
void	pa(t_node **a, t_node **b); 	// ### pa => a = {6,1,2,3,4,5}
void	pb(t_node *a, t_node *b); 	// ### pb => b = {1,6,7,8,9,0}
void	ra(t_node **a); 				// ### ra => a = {2,3,4,5,1}
void	rb(t_node **b); 				// ### rb => b = {7,8,9,0,6}
void	rr(t_node **a, t_node **b);     // ### rr => a = {2,3,4,5,1} && b = {7,8,9,0,6}
void	rra(t_node **a); 				// ### rra => a = {5,1,2,3,4}
void	rrb(t_node **b); 				// ### rrb => b = {0,6,7,8,9}
void	rrr(t_node **a, t_node **b);    // ### rrr => a = {5,1,2,3,4} && b = {0,6,7,8,9}
int	ft_atoi(const char *nptr);

t_node  *new_node(int value);
void ft_lstadd_front(t_node **lst, t_node *new);
void bubble_sort_list(t_node **list);

#endif