/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eloevenb <eloevenb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/19 19:40:28 by eloevenb          #+#    #+#             */
/*   Updated: 2025/02/25 02:22:18 by eloevenb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <string.h>

#include "constants.h"
#include "utils.h"
#include "types.h"
#include "arg_parser.h"
#include "ping.h"

int	parse_args(t_ping_data *ping_data, int argc, char *argv[])
{
	t_argument		*argument_list;
	t_argument_type	argument_types[2];
	t_argument		*iter;
	int				value_count;

	bzero(ping_data->options_buffer, 2 * sizeof(int));
	argument_types[0].data_type = OPTION;
	argument_types[0].short_name = 'v';
	strcpy(argument_types[0].long_name, "verbose");
	argument_types[0].option_index = VERBOSE;
	argument_types[1].data_type = OPTION;
	argument_types[1].short_name = '?';
	strcpy(argument_types[1].long_name, "help");
	argument_types[1].option_index = HELP;
	ping_data->timeout.tv_sec = 5;
	ping_data->timeout.tv_usec = 0;

	argument_list = parse_arguments(2, argument_types, argc, argv);
	if (!argument_list)
	{
		printf(INFO_USAGE);
		return (1);
	}
	ping_data->target = NULL;
	value_count = 0;
	iter = argument_list;
	while (iter)
	{
		if (iter->data_type == VALUE)
		{
			if (ping_data->target != NULL)
				free(ping_data->target);
			ping_data->target = strdup(iter->value);
			value_count++;
		} else if (iter->data_type == OPTION)
		{
			ping_data->options_buffer[argument_types[iter->arg_type_index].option_index] = 1;
		}
		iter = iter->next;
	}
	while (argument_list)
	{
		iter = argument_list->next;
		free_argument(argument_list);
		argument_list = iter;
	}
	if (value_count > 1)
	{
		printf(INFO_USAGE);
		return (1);
	}
	return (0);
}

int	main(int argc, char *argv[])
{
	t_ping_data	ping_data;
	t_rtt_lst	*rtt_lst;

	ping_data.target = NULL;
	if (argc < 2)
	{
		fprintf(stderr, ERR_MISSING_HOST_OPERAND);
		printf(INFO_USAGE);
		return (1);
	}
	if (parse_args(&ping_data, argc - 1, argv + 1) || !ping_data.target)
	{
		printf(INFO_USAGE);
		if (ping_data.target)
			free(ping_data.target);
		return (1);
	}
	if (ping_data.options_buffer[HELP])
	{
		printf(INFO_USAGE);
		free(ping_data.target);
		return (0);
	}
	ping_info(&ping_data, ping_data.target, 64, (uint16_t) getpid());
	rtt_lst = ping_target(&ping_data);
	if (rtt_lst)
		free_rtt_lst(rtt_lst);
	free(ping_data.target);
	return (0);
}