#ifndef ARG_PARSER_H
# define ARG_PARSER_H

# define DUPLICATE_ARGUMENTS 0

#include "types.h"

# define FT_OK 0
# define FT_ERROR 1

typedef enum {
	PARAMETER,
	OPTION,
	VALUE
}	E_ARG_DATA_TYPE;

typedef struct		s_argument_type {
	E_ARG_DATA_TYPE	data_type;
	E_OPTION_INDEX	option_index;
	int				arg_type_index;
	char			short_name;
	char			long_name[64];
}					t_argument_type;

typedef struct			s_argument {
	E_ARG_DATA_TYPE		data_type;
	int					arg_type_index;
	char				*value;
	struct s_argument	*next;
}						t_argument;

typedef struct			s_argument_list {
	t_argument			*begin;
	t_argument			*end;
}						t_argument_list;

// Here, argv starts at the actual first argument (not the program name) and argc is count of argv
// argument_types is a list of argument types (containing only parameters and options, which will be used to match the arguments) it should be null terminated.
t_argument	*parse_arguments(unsigned int argument_type_count, const t_argument_type *argument_types, unsigned int argc, char *argv[]);
void		free_argument_list(t_argument_list *lst);
int			parse_args(t_ping_data *ping_data, int argc, char *argv[]);
#endif