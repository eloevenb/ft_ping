/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eloevenb <eloevenb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/19 19:29:53 by eloevenb          #+#    #+#             */
/*   Updated: 2025/02/19 19:39:45 by eloevenb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>

#include "types.h"

/* ---------------OUTPUT------------- */
void echo_reply_received(unsigned int size, const char *target, unsigned int seq, unsigned int ttl, unsigned int rtt)
{
	printf("%d bytes from %s: icmp_seq=%d ttl=%d time=%d.%d ms\n", size, target, seq, ttl, rtt / 1000, rtt % 1000);
}

void ping_info(const char *target, const char *address, unsigned int payload_size, uint16_t id, int verbose)
{
	if (verbose)
		printf("PING %s (%s): %d data bytes, id 0x0%x = %d\n", target, address, payload_size, id, id);
	else
		printf("PING %s (%s): %d data bytes\n", target, address, payload_size);
}

void ping_statistics(const char *target, const t_ping_statistics *statistics)
{
	printf("--- %s ping statistics ---\n", target);
	printf("%d packets transmitted, %d packets received, %d%% packet loss\n",
		statistics->packets_transmitted,
		statistics->packets_received,
		(100 * (statistics->packets_transmitted - statistics->packets_received)) / statistics->packets_transmitted
	);
	printf("round-trip min/avg/max/stddev = %d.%03d/%d.%03d/%d.%03d/%d.%03d ms\n",
		statistics->min_rtt / 1000, statistics->min_rtt % 1000,
		statistics->mean_rtt / 1000, statistics->mean_rtt % 1000,
		statistics->max_rtt / 1000, statistics->max_rtt % 1000,
		statistics->stddev_rtt / 1000, statistics->stddev_rtt % 1000
	);
}
/* ---------------INPUT-------------- */
int	is_valid_ipv4(const char* address)
{
	struct in_addr	addr4;
	
	return inet_pton(AF_INET, address, &addr4);
}