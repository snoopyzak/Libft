#include "libft.h"

int	*ft_lstsize(t_list *lst)
{
	t_list	*tmp;
	int		count;

	/* I used a tmp variable so that we don't modify the 
     * existing list
     */
	if (!lst)
		return (NULL);
	tmp = lst;
	count = 0;
	while (tmp != NULL)
	{
		tmp = tmp->next;
		count++;
	}
	return (count);
}