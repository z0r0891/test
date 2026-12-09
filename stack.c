// #include <stdio.h>
// #include <stdlib.h>

// typedef struct Node {
//     int data;
//     struct Node *next;
//     struct Node *back;
// } stack;

// stack *one = NULL;

// <<<<<<< HEAD
// void	ft_lstdelone(t_list *lst, void (*del)(void *))
// {
// 	if (!lst || !del)
// 		return ;
// 	del(lst->content);
// =======
// void	ft_lstdelone(stack *lst, void (*del)(void *))
// {
// 	if (!lst || !del)
// 		return ;
// 	del(lst->data);
// >>>>>>> 05c8a66 (wissal)
// 	free(lst);
// }

// <<<<<<< HEAD
// void	ft_lstclear(t_list **lst, void (*del)(void *))
// {
// 	t_list	*start;
// 	t_list	*temp;
// =======
// void	ft_lstclear(stack **lst, void (*del)(void *))
// {
// 	stack	*start;
// 	stack	*temp;
// >>>>>>> 05c8a66 (wissal)

// 	if (!lst || !del)
// 		return ;
// 	start = *lst;
// 	while (start)
// 	{
// 		temp = start;
// 		start = start->next;
// <<<<<<< HEAD
// 		del(temp->content);
// =======
// 		del(temp->data);
// >>>>>>> 05c8a66 (wissal)
// 		free(temp);
// 	}
// 	*lst = NULL;
// }

// # swap

// algoh : Bubble sort adaptation    Chunk-based sorting (divide into √n chunks            Radix sort adaptation (LSD or MSD