/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eloevenb <eloevenb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/19 19:29:53 by eloevenb          #+#    #+#             */
/*   Updated: 2025/02/28 01:26:01 by eloevenb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <arpa/inet.h>

#include "types.h"

/* ---------------OUTPUT------------- */
void echo_reply_received(unsigned int size, const char *target, unsigned int seq, unsigned int ttl, unsigned int rtt)
{
	printf("%d bytes from %s: icmp_seq=%d ttl=%d time=%d.%d ms\n", size, target, seq, ttl, rtt / 1000, rtt % 1000);
}

void ping_info(t_ping_data *ping_data, const char *address, unsigned int payload_size, uint16_t id)
{
	if (ping_data->options_buffer[VERBOSE])
		printf("PING %s (%s): %d data bytes, id 0x0%x = %d\n", ping_data->target, address, payload_size, id, id);
	else
		printf("PING %s (%s): %d data bytes\n", ping_data->target, address, payload_size);
}

void ping_statistics(t_ping_data *ping_data, const t_ping_statistics *statistics)
{
	printf("--- %s ping statistics ---\n", ping_data->target);
	printf("%d packets transmitted, %d packets received, %d%% packet loss\n",
		statistics->packets_transmitted,
		statistics->packets_received,
		(100 * (statistics->packets_transmitted - statistics->packets_received)) / statistics->packets_transmitted
	);
	printf("round-trip min/avg/max/stddev = %.3f/%.3f/%.3f/%.3f ms\n",
		statistics->min_rtt,
		statistics->mean_rtt,
		statistics->max_rtt,
		statistics->stddev_rtt
	);
}
/* ---------------INPUT-------------- */
int	is_valid_ipv4(const char* address)
{
	struct in_addr	addr4;
	
	return inet_pton(AF_INET, address, &addr4);
}

/* ---------------RTT_LST------------ */
t_rtt_lst	*new_rtt_lst(int tv_sec, int tv_usec)
{
	t_rtt_lst	*new_lst;
	
	new_lst = (t_rtt_lst *) malloc(sizeof(t_rtt_lst));
	if (!new_lst)
		return (NULL);
	new_lst->next = NULL;
	new_lst->tv_sec = tv_sec;
	new_lst->tv_usec = tv_usec;
	return (new_lst);
}

void	add_rtt_lst(t_rtt_lst *lst, t_rtt_lst *elem)
{
	// lst should not be NULL here anyway
	if (!lst)
		return ;
	if (lst->next)
		add_rtt_lst(lst->next, elem);
	else
		lst->next = elem;
}

void	free_rtt_lst(t_rtt_lst *lst)
{
	if (!lst)
		return ;
	free_rtt_lst(lst->next);
	free(lst);
}

void	compute_ping_statistics(t_ping_data *ping_data, t_ping_statistics *ping_statistics)
{
	t_rtt_lst		*iter;
	double			rtt;
	int				count;

	ping_statistics->mean_rtt = 0.0f;
	ping_statistics->min_rtt = 0.0f;
	ping_statistics->max_rtt = 0.0f;
	ping_statistics->stddev_rtt = 0.0f;
	ping_statistics->packets_received = ping_data->received;
	ping_statistics->packets_transmitted = ping_data->transmitted;

	iter = ping_data->rtt_list;
	if (!iter)
	{
		printf("ITER IS NULL\n");
		return ;
	}
	count = 0;
	ping_statistics->min_rtt = (double) iter->tv_sec * 1000.0f + (double) iter->tv_usec / 1000.0f;
	ping_statistics->max_rtt = ping_statistics->min_rtt;
	while (iter)
	{
		rtt = (double) iter->tv_sec * 1000.0f + (double) iter->tv_usec / 1000.0f;
		ping_statistics->mean_rtt += (double) rtt;
		if (ping_statistics->min_rtt > rtt)
			ping_statistics->min_rtt = rtt;
		if (ping_statistics->max_rtt < rtt)
			ping_statistics->max_rtt = rtt;
		count++;
		iter = iter->next;
	}
	ping_statistics->mean_rtt /= count;
	if (count <= 1) 
	{
		ping_statistics->stddev_rtt = 0.0f;
		return ;
	}
	iter = ping_data->rtt_list;
	while (iter)
	{
		rtt = (double) iter->tv_sec * 1000.0f + (double) iter->tv_usec / 1000.0f;
		ping_statistics->stddev_rtt += (double) (rtt - ping_statistics->mean_rtt) * (rtt - ping_statistics->mean_rtt);
		iter = iter->next;
	}
	ping_statistics->stddev_rtt /= (double) (count - 1);
	ping_statistics->stddev_rtt = sqrt(ping_statistics->stddev_rtt);
}