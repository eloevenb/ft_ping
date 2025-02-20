
#ifndef FT_PING_TYPES_H
# define FT_PING_TYPES_H

#include <stdint.h>

typedef struct	s_icmp_header {
	uint8_t		type;		// ICMP message type
	uint8_t		code;		// Type sub-code
	uint16_t	checksum;
	uint16_t	id;
	uint16_t	seq;
}				t_icmp_header;

typedef enum {
	HELP,
	VERBOSE
}	E_OPTION_INDEX;

typedef struct	s_ping_data {
	int		options_buffer[2];
	// char	*parameters[n]; if we ever need parameters
	char	*target;
}				t_ping_data;
// the icmp header is 64 bits long (8 bytes)

// We will keep track of each packet for the final statistics (round trip time values)
typedef struct		s_packet_info {
	unsigned int	rtt;
	int				response_received;
}					t_packet_info;

typedef struct 				s_packet_list {
	struct s_packet_info	*packet_info;
	struct s_packet_list	*next;
}							t_packet_list;

typedef struct		s_ping_statistics {
	unsigned int	packets_transmitted;
	unsigned int	packets_received;
	unsigned int	min_rtt;			// Minimum Round Trip Time (RTT)
	unsigned int	mean_rtt;			// Mean Round Trip Time
	unsigned int	max_rtt;			// Max Round Trip Time
	unsigned int	stddev_rtt;			// Standard deviation of RTT
}					t_ping_statistics;

#endif