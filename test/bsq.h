#ifndef BSQ_H
# define BSQ_H

# include <stdbool.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>

typedef struct	s_data {
	int	h;
	int	w;
	char	e;
	char	o;
	char	f;
	char	**map;
	int		best;
	int		x;
	int		y;
}	t_data;

#endif