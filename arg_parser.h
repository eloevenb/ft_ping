#ifndef ARG_PARSER_H
# define ARG_PARSER_H

typedef enum {
	PARAMETER,
	OPTION,
	VALUE,
	END
}	E_ARGUMENT_TYPE;

typedef struct		s_argument {
	E_ARGUMENT_TYPE	type;
	char			short_name[16];
	char			long_name[64];
	const char		*value;
}					t_argument;

// Here, argv starts at the actual first argument (not the program name) and argc is count of argv
// argument_types is a list of argument types (containing only parameters and options, which will be used to match the arguments) it should be null terminated.
t_argument	*parse_arguments(int argument_type_count, const t_argument *argument_types, int argc, const char *argv[]);

#endif