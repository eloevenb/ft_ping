/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arg_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eloevenb <eloevenb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/19 21:59:23 by eloevenb          #+#    #+#             */
/*   Updated: 2025/02/20 01:07:02 by eloevenb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "arg_parser.h"
#include "constants.h"

// Replace the argument list by a chained list 
// to avoid overflow with options like -asdnvsnalknv
// Should be super easy, but not today lol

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

int	handle_long_name(unsigned int argument_type_count, const t_argument *argument_types, const char *arg, int arg_index, t_argument *argument_list)
{
	int	found;

	found = 0;
	for (unsigned int arg_type_index = 0; arg_type_index < argument_type_count; arg_type_index++)
	{
		if (strcmp(arg + 2, argument_types[arg_type_index].long_name) == 0)
		{
			argument_list[arg_index].type = argument_types[arg_type_index].type;
			argument_list[arg_index].arg_type_index = arg_type_index;
			argument_list[arg_index].value = NULL;
			arg_index++;
			found = 1;
			break ;
		}
	}
	return (found);
}

int handle_short_name(unsigned int argument_type_count, const t_argument *argument_types, const char *arg, int arg_index, t_argument *argument_list)
{
	int found;
	int expects_value;

	found = 0;
	expects_value = 0;
	for (size_t j = 0; j < strlen(arg) - 1; j++)
	{
		if (expects_value)
		{
			argument_list[arg_index].type = END;
			free_argument_list(argument_list);
			return (0);
		}
		for (unsigned int arg_type_index = 0; arg_type_index < argument_type_count; arg_type_index++)
		{
			if (arg[j + 1] == argument_types[arg_type_index].short_name)
			{
				argument_list[arg_index].type = argument_types[arg_type_index].type;
				argument_list[arg_index].arg_type_index = arg_type_index;
				argument_list[arg_index].value = NULL;
				if (argument_list[arg_index].type == PARAMETER)
					expects_value = 1;
				arg_index++;
				found++;
				break ;
			}
		}
		if (!found)
		{
			argument_list[arg_index].type = END;
			return (0);
		}
	}
	return (found);
}

t_argument	*parse_arguments(unsigned int argument_type_count, const t_argument *argument_types, unsigned int argc, char *argv[])
{
	unsigned int	i;
	t_argument		*argument_list;
	int				new_arg_index;
	int				expects_value;
	char			*dst;
	int				options_mode;
	int				found;

	i = 0;
	if (!argv || !argc)
		return (NULL);
	argument_list = (t_argument *) malloc((argc + 6) * sizeof(t_argument));
	if (!argument_list)
		return (NULL);
	argument_list[0].type = END;
	new_arg_index = 0;
	expects_value = 0;
	options_mode = 0;
	while (i < argc && argv[i])
	{
		if (argv[i][0] == '-' && argv[i][1] == '-')
		{
			// long-name
			if (expects_value)
			{
				argument_list[new_arg_index].type = END;
				free_argument_list(argument_list);
				fprintf(stderr, "Expects value\n");
				return (NULL);
			}
			if (!handle_long_name(argument_type_count, argument_types, argv[i], new_arg_index, argument_list))
			{
				argument_list[new_arg_index].type = END;
				free_argument_list(argument_list);
				printf("no match found (long name) at %s\n", argv[i] + 2);
				return (NULL);
			}
			new_arg_index++;
		} else if (argv[i][0] == '-')
		{
			// short-name
			if (expects_value)
			{
				argument_list[new_arg_index].type = END;
				free_argument_list(argument_list);
				fprintf(stderr, "Expects value\n");
				return (NULL);
			}
			found = handle_short_name(argument_type_count, argument_types, argv[i], new_arg_index, argument_list);
			if (!found)
			{
				printf("no match found at %s\n", argv[i] + 1);
				free_argument_list(argument_list);
				return (NULL);
			}
			new_arg_index += found;
		} else {
			// value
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
		if (argument_list[new_arg_index - 1].type == PARAMETER)
		{
			expects_value = 1;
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

int	parse_args(t_ping_data *ping_data, int argc, char *argv[])
{
	t_argument	*argument_list;
	t_argument	argument_types[2];
	int			value_count;

	bzero(ping_data->options_buffer, 2 * sizeof(int));
	argument_types[0].type = OPTION;
	argument_types[0].short_name = 'v';
	strcpy(argument_types[0].long_name, "verbose");
	argument_types[0].value = NULL;
	argument_types[0].option_index = VERBOSE;
	argument_types[1].type = OPTION;
	argument_types[1].short_name = '?';
	strcpy(argument_types[1].long_name, "help");
	argument_types[1].value = NULL;
	argument_types[1].option_index = HELP;

	argument_list = parse_arguments(2, argument_types, argc, argv);
	if (!argument_list)
	{
		printf(INFO_USAGE);
		return (1);
	}
	ping_data->target = NULL;
	value_count = 0;
	for (int i = 0; argument_list[i].type != END; i++)
	{
		if (argument_list[i].type == VALUE)
		{
			if (ping_data->target != NULL)
				free(ping_data->target);
			ping_data->target = strdup(argument_list[i].value);
			value_count++;
			printf("value : %s\n", argument_list[i].value);
		} else if (argument_list[i].type == OPTION)
		{
			printf("option name : %s\n", argument_types[argument_list[i].arg_type_index].long_name);
			ping_data->options_buffer[argument_types[argument_list[i].arg_type_index].option_index] = 1;
		}
	}
	free_argument_list(argument_list);
	if (value_count > 1)
	{
		printf(INFO_USAGE);
		return (1);
	}
	return (0);
}