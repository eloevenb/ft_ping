
#ifndef FT_PING_TYPES_H
# define FT_PING_TYPES_H

#include <stdint.h>
#include <sys/time.h>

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

// We will keep track of each packet for the final statistics (round trip time values)
typedef struct 			s_rtt_lst {
	int					tv_sec;
	int					tv_usec;
	struct s_rtt_lst	*next;
}						t_rtt_lst;

typedef struct		s_ping_data {
	int				options_buffer[2];
	// char			*parameters[n];
	char			*target;
	struct timeval	timeout;
	t_rtt_lst		*rtt_list;
	int				transmitted;
	int				received;
	int				seq_max;
	int				sockfd;
}					t_ping_data;

typedef struct		s_packet_info {
	unsigned int	rtt;
	int				response_received;
}					t_packet_info;

typedef struct 				s_packet_list {
	struct s_packet_info	*packet_info;
	struct s_packet_list	*next;
}							t_packet_list;

typedef struct		s_ping_statistics {
	int		packets_transmitted;
	int		packets_received;
	double	min_rtt;			// Minimum Round Trip Time (RTT)
	double	mean_rtt;			// Mean Round Trip Time
	double	max_rtt;			// Max Round Trip Time
	double	stddev_rtt;			// Standard deviation of RTT
}					t_ping_statistics;

#endif