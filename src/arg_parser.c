/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arg_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eloevenb <eloevenb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/19 21:59:23 by eloevenb          #+#    #+#             */
/*   Updated: 2025/03/09 14:38:46 by eloevenb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "arg_parser.h"
#include "constants.h"


void	add_argument(t_argument *new, t_argument **list)
{
	if (!list)
		return ;
	if (!(*list))
		*list = new;
	else
		add_argument(new, &((*list)->next));
}

void	free_argument(t_argument *argument)
{
	if (argument)
	{
		if (argument->value)
			free(argument->value);
		argument->value = NULL;
		free(argument);
	}
}

void	free_argument_list(t_argument_list *lst)
{
	t_argument	*iter;
	t_argument	*next;

	iter = lst->begin;
	while (iter != NULL)
	{
		next = iter->next;
		free_argument(iter);
		iter = next;
	}
	lst->begin = NULL;
	lst->end = NULL;
}

t_argument	*find_argument(t_argument_list *lst, int arg_type_index)
{
	t_argument	*iter;

	if (lst && lst->begin)
	{
		iter = lst->begin;
		while (iter && iter->arg_type_index != arg_type_index)
		{
			iter = iter->next;
		}
		if (iter && iter->arg_type_index == arg_type_index)
			return iter;
	}
	return (NULL);
}


t_argument	*add_matched_data_type(t_argument_list *lst, E_ARG_DATA_TYPE data_type, int arg_type_index)
{
	t_argument	*new_argument;
	t_argument	*found;

	if (!DUPLICATE_ARGUMENTS && lst)
	{
		found = find_argument(lst, arg_type_index);
		if (found)
			return (found);
	}
	new_argument = (t_argument *) malloc(sizeof(t_argument));
	if (!new_argument)
		return (NULL);
	new_argument->arg_type_index = arg_type_index;
	new_argument->value = NULL;
	new_argument->next = NULL;
	new_argument->data_type = data_type;
	if(lst->end)
		lst->end->next = new_argument;	
	if (!lst->begin)
		lst->begin = new_argument;
	lst->end = new_argument;
	return (lst->end);
}

t_argument	*add_value(t_argument_list *lst, const char *value)
{
	t_argument	*new_argument;

	if (!value)
		return (NULL);
	if (lst->end && lst->end->data_type == PARAMETER && lst->end->value == NULL)
	{
		lst->end->value = strdup(value);
		if (!lst->end->value)
			return (NULL);
	}
	else {
		new_argument = (t_argument *) malloc(sizeof(t_argument));
		if (!new_argument)
			return (NULL);
		new_argument->arg_type_index = -1;
		new_argument->next = NULL;
		new_argument->data_type = VALUE;
		new_argument->value = strdup(value);

		if (lst->end)
			lst->end->next = new_argument;
		if (!lst->begin)
			lst->begin = new_argument;
		lst->end = new_argument;
		if (!new_argument->value)
		{
			free(new_argument);
			return (NULL);
		}
	}
	return (lst->end);
}

int handle_short_name(unsigned int argument_type_count, const t_argument_type *argument_types, const char *argument, t_argument_list *lst)
{
	int found;

	if (lst->end && lst->end->data_type == PARAMETER && !lst->end->value)
		return (FT_ERROR);
	found = 0;
	while (*argument)
	{
		for (unsigned int arg_type = 0; arg_type < argument_type_count; arg_type++)
		{
			if (argument_types[arg_type].short_name == *argument)
			{
				if (!add_matched_data_type(lst, argument_types[arg_type].data_type, arg_type))
					return (FT_ERROR);
				if (argument_types[arg_type].data_type == PARAMETER && argument[1])
					return (FT_ERROR);
				found = 1;
				break ;
			}
		}
		argument = argument + 1;
	}
	return (found ? FT_OK : FT_ERROR);
}

int	handle_long_name(unsigned int argument_type_count, const t_argument_type *argument_types, const char *argument, t_argument_list *lst)
{
	int	found;

	if (lst->end && lst->end->data_type == PARAMETER && !lst->end->value)
		return (FT_ERROR);
	found = 0;
	for (unsigned int arg_type = 0; arg_type < argument_type_count; arg_type++)
	{
		if (strcmp(argument_types[arg_type].long_name, argument) == 0)
		{
			if (!add_matched_data_type(lst, argument_types[arg_type].data_type, arg_type))
				return (FT_ERROR);
			found = 1;
			break ;
		}
	}
	return (found ? FT_OK : FT_ERROR);
}

t_argument	*parse_arguments(unsigned int argument_type_count, const t_argument_type *argument_types, unsigned int argc, char *argv[])
{
	unsigned int	i;
	t_argument_list	argument_list;

	i = 0;
	if (!argv || !argc)
		return (NULL);
	argument_list.begin = NULL;
	argument_list.end = NULL;
	while (i < argc && argv[i])
	{
		if (argv[i][0] == '-' && argv[i][1] == '-')
		{
			// long-name
			if (handle_long_name(argument_type_count, argument_types, argv[i] + 2, &argument_list) != FT_OK)
			{
				free_argument_list(&argument_list);
				printf("no match found (long name) at -%s-\n", argv[i] + 2);
				return (NULL);
			}
		} else if (argv[i][0] == '-')
		{
			// short-name
			if (handle_short_name(argument_type_count, argument_types, argv[i], &argument_list) != FT_OK)
			{
				printf("no match found at %s\n", argv[i] + 1);
				free_argument_list(&argument_list);
				return (NULL);
			}
		} else {
			// value
			if (!add_value(&argument_list, argv[i]))
			{
				printf("Error while parsing %s\n", argv[i]);
				free_argument_list(&argument_list);
				return (NULL);
			}
		}
		i++;
	}
	if (argument_list.end->data_type == PARAMETER && argument_list.end->value == NULL)
	{
		free_argument_list(&argument_list);
		return (NULL);
	}
	return (argument_list.begin);
}