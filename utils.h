#ifndef FT_PING_UTILS_H
# define FT_PING_UTILS_H

#include "types.h"

/* ---------------OUTPUT------------- */
void echo_reply_received(unsigned int size, const char *target, unsigned int seq, unsigned int ttl, unsigned int rtt);
void ping_info(const char *target, const char *address, unsigned int payload_size, uint16_t id, int verbose);
void ping_statistics(const char *target, const t_ping_statistics *statistics);

/* ---------------INPUT-------------- */
int	is_valid_ipv4(const char* address);

#endif