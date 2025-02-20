/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eloevenb <eloevenb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/19 19:40:28 by eloevenb          #+#    #+#             */
/*   Updated: 2025/02/20 19:57:16 by eloevenb         ###   ########.fr       */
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

int	main(int argc, char *argv[])
{
	t_ping_data	ping_data;

	ping_data.target = NULL;
	if (argc < 2)
	{
		fprintf(stderr, ERR_MISSING_HOST_OPERAND);
		printf(INFO_USAGE);
		return (1);
	}
	if (parse_args(&ping_data, argc - 1, argv + 1))
	{
		if (ping_data.target)
			free(ping_data.target);
		return (1);
	}
	if (ping_data.options_buffer[HELP])
	{
		printf(INFO_USAGE);
		return (0);
	}
	if (ping_data.options_buffer[HELP])
		printf("Help option enabled\n");
	if (ping_data.options_buffer[VERBOSE])
		printf("Verbose option enabled\n");
	if (ping_data.target)
		printf("Target defined : %s\n", ping_data.target);
	free(ping_data.target);
	return (0);
}