#ifndef LIFE_H
# define LIFE_H

# include <stdlib.h>
# include <stdio.h>
# include <stdbool.h>
# include <unistd.h>

typedef struct	s_board {
	int	w;
	int	h;
	int	i;
	char	**rows;
	char	**res;
}	t_board;

#endif