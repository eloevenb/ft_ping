/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eloevenb <eloevenb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/19 19:40:28 by eloevenb          #+#    #+#             */
/*   Updated: 2025/02/19 19:42:14 by eloevenb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

#include "constants.h"
#include "utils.h"
#include "types.h"

int	main(int argc, char *argv[])
{
	if (argc < 2)
	{
		fprintf(stderr, ERR_MISSING_HOST_OPERAND);
		printf(INFO_USAGE);
		return (1);
	}
	return (0);
}