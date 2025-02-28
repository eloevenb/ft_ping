#ifndef FT_PING_UTILS_H
# define FT_PING_UTILS_H

#include "types.h"

/* ---------------OUTPUT------------- */
void echo_reply_received(unsigned int size, const char *target, unsigned int seq, unsigned int ttl, unsigned int rtt);
void ping_info(t_ping_data *ping_data, const char *address, unsigned int payload_size, uint16_t id);
void ping_statistics(t_ping_data *ping_data, const t_ping_statistics *statistics);

/* ---------------INPUT-------------- */
int	is_valid_ipv4(const char* address);

/* --------------RTT_LST--------------*/
t_rtt_lst	*new_rtt_lst(int tv_sec, int tv_usec);
void	add_rtt_lst(t_rtt_lst *lst, t_rtt_lst *elem);
void	free_rtt_lst(t_rtt_lst *lst);


void	compute_ping_statistics(t_ping_data *ping_data, t_ping_statistics *ping_statistics);

#endif