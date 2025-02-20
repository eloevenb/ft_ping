#ifndef ARG_PARSER_H
# define ARG_PARSER_H

#include "types.h"

typedef enum {
	PARAMETER,
	OPTION,
	VALUE,
	END
}	E_ARGUMENT_TYPE;

typedef struct		s_argument {
	E_ARGUMENT_TYPE	type;
	E_OPTION_INDEX	option_index;
	int				arg_type_index;
	char			short_name;
	char			long_name[64];
	char			*value;
}					t_argument;

// Here, argv starts at the actual first argument (not the program name) and argc is count of argv
// argument_types is a list of argument types (containing only parameters and options, which will be used to match the arguments) it should be null terminated.
t_argument	*parse_arguments(unsigned int argument_type_count, const t_argument *argument_types, unsigned int argc, char *argv[]);
void		free_argument_list(t_argument *arguments);
int			parse_args(t_ping_data *ping_data, int argc, char *argv[]);
#endif