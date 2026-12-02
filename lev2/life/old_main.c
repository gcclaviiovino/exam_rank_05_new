#include "life.h"

int	main(int ac, char **av) {
	if (ac != 4)
		return 0;
	t_board	board;
	if (!init_struct(&board, av))
		return 0;
	char	*input = read_input();
	if (!input)
		return 0;
	draw_cells(&board, input);
	start_game(&board);
	if (board.i != 0)
		print_board(board.res);
	free_all(&board);
}

bool	init_struct(t_board *board, char **av) {
	board->w = (atoi(av[1]) > 0) ? atoi(av[1]) : 0;
	board->h = (atoi(av[2]) > 0) ? atoi(av[2]) : 0;
	board->i = (atoi(av[3]) >= 0) ? atoi(av[3]) : -1;
	if (board->w == 0 || board->h == 0 || board->i == -1)
		return false;
	board->rows = malloc(sizeof(char*) * (board->h + 1));
	if (!board->rows)
		return false;
	for (int i = 0; i < board->h; i++) {
		board->rows[i] = calloc(board->w + 1, sizeof(char));
		if (!board->rows[i])
			return false;
	}
	board->res = malloc(sizeof(char *) * (board->h + 1));
	if (!board->res)
		return false;
	for (int i = 0; i < board->h; i++) {
		(board->res)[i] = calloc(board->w + 1, sizeof(char));
		if (!board->res[i])
			return false;
	}
	board->rows[board->h] = NULL;
	board->res[board->h] = NULL;
	return true;
}

char	*read_input() {
	char	*buff = malloc(sizeof(char) * 1025);
	ssize_t check = read(STDIN_FILENO, buff, 1024);
	if (check < 0) {
		free(buff);
		return NULL;
	}
	char	*new = realloc(buff, (sizeof(char) * check + 1));
	new[check] = '\0';
	// free(buff);
	return new;
}

static void	draw_rest(t_board *board) {
	for (int i = 0; i < board->h; i++) {
		for (int j = 0; j < board->w; j++) {
			if (board->rows[i][j] != 'O')
				board->rows[i][j] = ' ';
		}
	}
}

void	draw_cells(t_board *board, char *input) {
	int	r = 0;
	int	c = 0;
	int	i = 0;
	bool	writing = false;

	// set_board(board);
	while (board->rows[r] && input[i]) {
		if (input[i] == 'w')
			r--;
		else if (input[i] == 'a')
			c--;
		else if (input[i] == 's')
			r++;
		else if (input[i] == 'd')
			c++;
		else if (input[i] == 'x') {
			if (writing == false)
				writing = true;
			else
				writing = false;
		}

		if (writing == true)
			board->rows[r][c] = 'O';
		// else
		// 	board->rows[r][c] = ' ';
		i++;
	}
	draw_rest(board);
	if (board->i == 0)
		print_board(board->rows);
}

static int	count_in_rw(int r, int c, t_board board) {
	int	count = 0;
	if (c + 1 < board.w)
		count += (board.rows[r][c + 1] == 'O') ? 1 : 0;
	if (c - 1 >= 0)
		count += (board.rows[r][c - 1] == 'O') ? 1 : 0;
	return count;
}

static int	count_in_cl(int r, int c, t_board board) {
	int count = 0;
	if (r != 0)
		count += (board.rows[r - 1][c] == 'O') ? 1 : 0;
	if (r + 1 != board.h)
		count += (board.rows[r + 1][c] == 'O') ? 1 : 0;
	return count;
}

static int	count_in_d(int r, int c, t_board board) {
	int	count = 0;
	if (c - 1 >= 0 && r - 1 >= 0)
		count += (board.rows[r - 1][c - 1] == 'O') ? 1 : 0;
	if (c + 1 < board.w && r + 1 < board.h)
		count += (board.rows[r + 1][c + 1] == 'O') ? 1 : 0;
	if (c - 1 >= 0 && r + 1 < board.h)
		count += (board.rows[r + 1][c - 1] == 'O') ? 1 : 0;
	if (c + 1 < board.w && r - 1 >= 0)
		count += (board.rows[r - 1][c + 1] == 'O') ? 1 : 0;
	return count;
}

static int	count_alive(int r, int c, t_board board) {
	int	count = 0;
	count += count_in_rw(r, c, board);
	count += count_in_cl(r, c, board);
	count += count_in_d(r, c, board);
	return count;
}

static char	make_status(bool curr, int alive_n) {
	// true = alive;
	if (curr == true) {
		if (alive_n == 2 || alive_n == 3)
			return 'O';
		else
			return ' ';
	}
	else {
		if (alive_n == 3)
			return 'O';
		else
			return ' ';
	}
}

void	print_board(char **board) {
	for (int i = 0; board[i]; i++) {
		for (int j = 0; board[i][j]; j++) {
			putchar(board[i][j]);
		}
		putchar('\n');
	}
}

void	board_copy(t_board *board, char **res) {
	if (!res || !*res)
		return ;

	for (int i = 0; i < board->h; i++) {
		for (int j = 0; j < board->w; j++) {
			board->rows[i][j] = res[i][j];
		}
	}
}

void	start_game(t_board *board) {
	for (int i = 0; i < board->i; i++) {
		int	r = -1;
		while (board->rows[++r]) {
			int c = -1;
			while (board->rows[r][++c]) {
				board->res[r][c] = make_status((board->rows[r][c] == 'O') ? true : false, count_alive(r, c, *board));
			}
		}
		board_copy(board, board->res);
	}
}

void	free_all(t_board *board) {
	if (board->rows) {
		for (int i = 0; board->rows[i]; i++)
			free(board->rows[i]);
	}

	if (board->res) {
		for (int i = 0; board->res[i]; i++)
			free(board->res[i]);
	}
}