/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ping.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eloevenb <eloevenb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 20:05:47 by eloevenb          #+#    #+#             */
/*   Updated: 2025/03/09 16:28:01 by eloevenb         ###   ########.fr       */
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
#include <netdb.h>

#include "ping.h"
#include "constants.h"
#include "utils.h"
#include "types.h"

int resolve_hostname(const char *hostname, struct in_addr *addr) {
    struct hostent *host_entry = gethostbyname(hostname);
    if (host_entry == NULL) {
        fprintf(stderr, "ft_ping: %s: Name or service not known\n", hostname);
        return -1;
    }
    memcpy(addr, host_entry->h_addr_list[0], sizeof(struct in_addr));
    return 0;
}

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
		// We should check if the response is from the right sender
		ip_header = (struct iphdr*)packet;
		
		icmp_header = (struct icmphdr*)(packet + (ip_header->ihl * 4));
		if (icmp_header->type == ICMP_ECHOREPLY) {
			echo_reply_received(sizeof(packet) - sizeof(struct iphdr), target, seq - 1, ip_header->ttl, (unsigned int) 1000000 * (end.tv_sec - start->tv_sec) + (end.tv_usec - start->tv_usec));
			received = 1;
		}
	}
	if (received)	
		return (new_rtt_lst((end.tv_sec - start->tv_sec), (end.tv_usec - start->tv_usec)));
	return (NULL);
}

void ping_target(t_ping_data *ping_data)
{
    t_icmp_header icmp_header;
    struct sockaddr_in target_addr;
    char packet[sizeof(t_icmp_header) + 56]; // ICMP header + payload (including timestamp)
    struct timeval start;
    int seq;
    t_rtt_lst *new_elem;
	unsigned char fixed_pattern[] = {0xd4, 0xa9, 0x01, 0x00, 0x00, 0x00, 0x00, 0x01};

    ping_data->sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (ping_data->sockfd < 0)
    {
        perror(ERR_SOCKET);
        return;
    }

    setsockopt(ping_data->sockfd, SOL_SOCKET, SO_RCVTIMEO, &(ping_data->timeout), sizeof(ping_data->timeout));

    icmp_header.type = ICMP_ECHO;
    icmp_header.code = 0;
    icmp_header.id = htons(getpid());
    target_addr.sin_family = AF_INET;
    target_addr.sin_port = 0;

    if (is_valid_ipv4(ping_data->target))
        target_addr.sin_addr.s_addr = inet_addr(ping_data->target);
    else
    {
        if (resolve_hostname(ping_data->target, &(target_addr.sin_addr)) != 0)
            return;
    }

    ping_data->rtt_list = NULL;
    seq = 1;
    ping_data->transmitted = 0;
    ping_data->received = 0;
    ping_info(ping_data, ping_data->target, sizeof(packet) - sizeof(t_icmp_header), (uint16_t) getpid());
    while (seq <= ping_data->seq_max || ping_data->seq_max == 0)
    {
        icmp_header.seq = htons(seq);
        icmp_header.checksum = 0;

        // Include the seven-byte timestamp in the payload
        gettimeofday(&start, NULL);
        memcpy(packet + sizeof(t_icmp_header), &start.tv_sec, sizeof(start.tv_sec));
        memcpy(packet + sizeof(t_icmp_header) + sizeof(start.tv_sec), &start.tv_usec, 3);

        // The payload data is a fixed pattern of 8 bytes followed by an incrementing sequence of 40 bytes.s
		memcpy(packet + sizeof(t_icmp_header) + 8, fixed_pattern, sizeof(fixed_pattern));
        for (int i = 0; i < 40; i++)
        {
            packet[sizeof(t_icmp_header) + 8 + sizeof(fixed_pattern) + i] = i + 2;
        }

        memcpy(packet, &icmp_header, sizeof(icmp_header));
        icmp_header.checksum = calculate_checksum(packet, sizeof(t_icmp_header) + 56);
        memcpy(packet, &icmp_header, sizeof(icmp_header));

        if (sendto(ping_data->sockfd, packet, sizeof(packet), 0, (struct sockaddr*) &target_addr, sizeof(target_addr)) <= 0)
        {
            perror(ERR_SENDTO);
            close(ping_data->sockfd);
            return;
        }
        ping_data->transmitted++;

        // Receive the reply (if packet was successfully sent)
        new_elem = read_response(ping_data->sockfd, ping_data->target, seq, &start);
        if (new_elem)
        {
            if (!ping_data->rtt_list)
                ping_data->rtt_list = new_elem;
            else
                add_rtt_lst(ping_data->rtt_list, new_elem);
            ping_data->received++;
        }
        seq++;
        sleep(1); // wait 1 second in between each ping
    }
    close(ping_data->sockfd);
}
