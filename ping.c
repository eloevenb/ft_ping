/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ping.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eloevenb <eloevenb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 20:05:47 by eloevenb          #+#    #+#             */
/*   Updated: 2025/02/27 20:35:47 by eloevenb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/ip_icmp.h>
#include <sys/time.h>
#include <errno.h>

#include "ping.h"
#include "constants.h"
#include "utils.h"
#include "types.h"

uint16_t calculate_checksum(void *b, int len) {
    uint16_t	*buf = b;
    uint32_t	sum = 0;
    uint16_t	result;

    for (sum = 0; len > 1; len -= 2)
        sum += *buf++;
    if (len == 1)
        sum += *(uint8_t *)buf;
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    result = ~sum;
    return result;
}

t_rtt_lst	*read_response(int sockfd, const char *target, int seq, struct timeval *start)
{
	char				packet[sizeof(struct iphdr) + sizeof(struct icmphdr) + 56];
    struct iphdr		*ip_header;
    struct icmphdr		*icmp_header;
    struct sockaddr_in	sender;
	struct timeval		end;
    socklen_t sender_len = sizeof(sender);
	int					received;

	received = 0;
	while (!received)
	{
		ssize_t packet_len = recvfrom(sockfd, packet, sizeof(packet), 0, (struct sockaddr*)&sender, &sender_len);
		if (packet_len < 0) {
			perror("recvfrom error");
			return (NULL);
		}
		gettimeofday(&end, NULL);
		
		// Point to the IP header in the received packet
		ip_header = (struct iphdr*)packet;
		
		icmp_header = (struct icmphdr*)(packet + (ip_header->ihl * 4));
		if (icmp_header->type == ICMP_ECHOREPLY) {
			echo_reply_received(56, target, seq, ip_header->ttl, (unsigned int) 1000000 * (end.tv_sec - start->tv_sec) + (end.tv_usec - start->tv_usec));
			received = 1;
		}
	}
	return (new_rtt_lst((end.tv_sec - start->tv_sec), (end.tv_usec - start->tv_usec)));
}

t_rtt_lst *ping_target(t_ping_data *ping_data)
{
	int					sockfd;
	t_icmp_header		icmp_header;
	struct sockaddr_in	target_addr;
	char				packet[sizeof(t_icmp_header) + 56]; // ICMP header + 56 bytes payload
	struct timeval		start;
	int					seq;
	t_rtt_lst			*rtt_lst;
	t_rtt_lst			*new_elem;


	sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
	if (sockfd < 0)
	{
		perror(ERR_SOCKET);
		return (NULL);
	}

	setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &(ping_data->timeout), sizeof(ping_data->timeout));

	icmp_header.type = ICMP_ECHO;
	icmp_header.code = 0;
	icmp_header.id = htons(getpid());
	target_addr.sin_family = AF_INET;
	
	if (is_valid_ipv4(ping_data->target))
		target_addr.sin_addr.s_addr = inet_addr(ping_data->target);
	else
	{
		printf("treated as a hostname\n");
		// NOT IMPLEMENTED YET
		return (NULL);
	}

	rtt_lst = NULL;
	seq = 1;
	while (seq <= 5) { 
		icmp_header.seq = htons(seq);
		icmp_header.checksum = 0;
		
		memcpy(packet, &icmp_header, sizeof(icmp_header));
		icmp_header.checksum = calculate_checksum(packet, sizeof(t_icmp_header) + 56);
		memcpy(packet, &icmp_header, sizeof(icmp_header));

		gettimeofday(&start, NULL);

		if (sendto(sockfd, packet, sizeof(packet), 0, (struct sockaddr*) &target_addr, sizeof(target_addr)) <= 0)
		{
			perror(ERR_SENDTO);
			close(sockfd);
			if (rtt_lst)
				free_rtt_lst(rtt_lst);
			return (NULL);
		}

		// Receive the reply (if packet was successfuly sent)
		new_elem = read_response(sockfd, ping_data->target, seq, &start);
		if (!new_elem)
		{
			if (rtt_lst)
				free_rtt_lst(rtt_lst);
			return (NULL);
		}
		else
		{
			if (!rtt_lst)
				rtt_lst = new_elem;
			else
				add_rtt_lst(rtt_lst, new_elem);
		}
		seq++;
		sleep(1); // wait 1 second in between each ping
	}
	
	close(sockfd);
	return (rtt_lst);
}