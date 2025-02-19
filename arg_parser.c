/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arg_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eloevenb <eloevenb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/19 21:59:23 by eloevenb          #+#    #+#             */
/*   Updated: 2025/02/19 22:26:19 by eloevenb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "arg_parser.h"

void	free_argument_list(t_argument *arguments)
{
	int	i;

	if (!arguments)
		return ;
	i = 0;
	while (arguments[i].type != END)
	{
		if ((arguments[i].type == PARAMETER || arguments[i].type == VALUE) && arguments[i].value)
		{
			free(arguments[i].value);
		}
		i++;
	}
	free(arguments);
}

t_argument	*parse_arguments(unsigned int argument_type_count, const t_argument *argument_types, unsigned int argc, const char *argv[])
{
	int			i;
	int			j;
	t_argument	*argument_list;
	int			found_match;
	int			new_arg_index;
	int			expects_value;
	char		*dst;

	i = 0;
	if (!argv || !argc)
		return (NULL);
	argument_list = (t_argument *) malloc(argc * sizeof(t_argument));
	if (!argument_list)
		return (NULL);
	argument_list[0].type = END;
	new_arg_index = 0;
	expects_value = 0;
	while (i < argc && argv[i]) // loop over every argument
	{
		j = 0;
		found_match = 0;
		while (j < argument_type_count)
		{
			if (strcmp(argv[i], argument_types[j].long_name) == 0 || strcmp(argv[i], argument_types[j].short_name) == 0)
			{
				if (expects_value)
				{
					argument_list[new_arg_index].type = END;
					free_argument_list(argument_list);
					return (NULL);
				}
				argument_list[new_arg_index].type = argument_types[j].type;
				strcpy(argument_list[new_arg_index].long_name, argument_types[j].long_name);
				strcpy(argument_list[new_arg_index].short_name, argument_types[j].short_name);
				argument_list[new_arg_index].value = NULL;
				if (argument_list[new_arg_index].type == PARAMETER)
					expects_value = 1;
				new_arg_index++;
				found_match = 1;
				break ;
			}
			j++;
		}
		if (!found_match)
		{
			dst = strdup(argv[i]);
			if (!dst)
			{
				argument_list[new_arg_index].type = END;
				free_argument_list(argument_list);
				return (NULL);
			}
			if (expects_value)
				argument_list[new_arg_index - 1].value = dst;
			else 
			{
				argument_list[new_arg_index].type = VALUE;
				argument_list[new_arg_index].value = dst;
				new_arg_index++;
			}
			expects_value = 0;
		}
		i++;
	}
	argument_list[new_arg_index].type = END;
	if (expects_value)
	{
		free_argument_list(argument_list);
		return (NULL);
	}
	return (argument_list);
}