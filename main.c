/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eloevenb <eloevenb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/19 19:40:28 by eloevenb          #+#    #+#             */
/*   Updated: 2025/02/19 22:46:26 by eloevenb         ###   ########.fr       */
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

t_argument	*parse_args(int argc, char *argv[])
{
	t_argument	*argument_list;
	t_argument	argument_types[2];
	
	argument_types[0].type = OPTION;
	strcpy(argument_types[0].short_name, "-v");
	strcpy(argument_types[0].long_name, "--verbose");
	argument_types[0].value = NULL;
	argument_types[1].type = OPTION;
	strcpy(argument_types[1].short_name, "-?");
	strcpy(argument_types[1].long_name, "--help");
	argument_types[1].value = NULL;
	argument_list = parse_arguments(2, argument_types, argc - 1, argv + 1);
	if (!argument_list)
	{
		printf(INFO_USAGE);
		return (NULL);
	}
	return (argument_list);
}

int	main(int argc, char *argv[])
{
	t_argument	*argument_list;
	if (argc < 2)
	{
		fprintf(stderr, ERR_MISSING_HOST_OPERAND);
		printf(INFO_USAGE);
		return (1);
	}
	argument_list = parse_args(argc, argv);
	if (!argument_list)
		return (1);
	for (int i = 0; argument_list[i].type != END; i++)
	{
		if (argument_list[i].type == OPTION)
		{
			printf("Option found : %s\n", argument_list[i].long_name);
		} else if (argument_list[i].type == VALUE) {
			printf("Value found : %s\n", argument_list[i].value);
		}
	}
	free_argument_list(argument_list);
	return (0);
}