#include "life.h"

static char	**new_grid(int w, int h) {
	char	**g = calloc(h + 1, sizeof(char *));
	if (!g)
		return NULL;
	for (int r = 0; r < h; r++) {
		if (!(g[r] = calloc(w + 1, sizeof(char))))
			return NULL;
		for (int c = 0; c < w; c++) {
			g[r][c] = ' ';
		}
	}
	return g;
}

static void	draw_cells(t_board *board, char *in) {
	if (!in)
		return ;
	int	c = 0;
	int r = 0;
	bool	pen = false;
	for (int i = 0; board->rows[r] && in[i]; i++) {
		r += (in[i] == 's') - (in[i] == 'w');
		c += (in[i] == 'd') - (in[i] == 'a');
		if (in[i] == 'x')
			pen = !pen;
		if (pen)
			board->rows[r][c] = 'O';
	}
}

static int	count_alive(t_board b, int r, int c) {
	int	n = 0;
	for (int y = r - 1; y <= r + 1; y++) {
		for (int x = c - 1; x <= c + 1; x++) {
			if ((y != r || x != c) && y >= 0 && y < b.h && x >= 0 && x < b.w)
				n += (b.rows[y][x] == '0');
		}
	}
	return n;
}

static void	do_step(t_board *board) {
	for (int r = 0; board->rows[r]; r++) {
		for (int c = 0; board->rows[r][c]; c++) {
			int	n = count_alive(*board, r, c);
			board->res[r][c] = (n == 3 || (n == 2 && board->rows[r][c] == 'O')) ? 'O' : ' ';
		}
	}
	char **tmp = board->rows;
	board->rows = board->res;
	board->res = tmp;
}

static void	print_grid(char **g){
	for (int r = 0; g[r]; r++) {
		for (int c = 0; g[r][c]; c ++) {
			putchar(g[r][c]);
		}
		putchar('\n');
	}
}

static void	free_grid(char **g) {
	for (int r = 0; g[r]; r++) {
		free(g[r]);
	}
	free(g);
}

int	main(int ac, char **av) {
	if (ac != 4)
		return 1;
	t_board	board = {atoi(av[1]), atoi(av[2]), atoi(av[3]), NULL, NULL};
	if (board.w <= 0 || board.h <= 0 || board.i < 0 ||
		!(board.rows = new_grid(board.w, board.h)) || !(board.res = new_grid(board.w, board.h)))
		return 1;
	char	input[1025];
	ssize_t	check = read(STDIN_FILENO, input, 1024);
	if (check >= 0) {
		input[check] = '\0';
		draw_cells(&board, input);
		while(board.i--)
			do_step(&board);
		print_grid(board.rows);
	}
	free_grid(board.res);
	free_grid(board.rows);
}