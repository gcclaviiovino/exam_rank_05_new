#ifndef BSQ_H
# define BSQ_H

# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <stdbool.h>

typedef struct s_data
{
	int		h;
	int		w;
	char	e;
	char	o;
	char	f;
	char	**map;
	int		x;
	int		y;
	int		best;
} t_data;


#endif