/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eloevenb <eloevenb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/19 19:40:28 by eloevenb          #+#    #+#             */
/*   Updated: 2025/02/20 01:01:21 by eloevenb         ###   ########.fr       */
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
	
	if (argc < 2)
	{
		fprintf(stderr, ERR_MISSING_HOST_OPERAND);
		printf(INFO_USAGE);
		return (1);
	}
	if (parse_args(&ping_data, argc - 1, argv + 1))
	{
		return (1);
	}
	if (ping_data.options_buffer[HELP])
	{
		printf(INFO_USAGE);
		return (0);
	}
	return (0);
}