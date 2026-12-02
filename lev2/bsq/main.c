#include "bsq.h"

static bool	pr(char c) {
	return c >= 32 && c <= 126;
}

static int	min(int a, int b) {
	return a < b ? a : b;
}

static void	free_map(char **map) {
	for (int i = 0; map && map[i]; i++)
		free(map[i]);
	free(map);
}

static bool	read_grid(FILE *f, t_data *d) {
	for (int i = 0; i < d->h; i++) {
		size_t	size = 0;
		ssize_t	len = getline(&d->map[i], &size, f);
		if (len <= 1 || d->map[i][--len] != '\n')
			return false;
		d->map[i][len] = '\0';
		if (i == 0)
			d->w = len;
		if (len != d->w)
			return false;
		for (int c = 0; c < len; c++)
			if (d->map[i][c] != d->e && d->map[i][c] != d->o)
				return false;
	}
	return true;
}

static bool	solve(t_data *d) {
	int	*dp = calloc(d->h * d->w, sizeof(int));
	if (!dp)
		return false;
	d->best = d->x = d->y = 0;
	for (int i = 0; i < d->h; i++)
		for (int j = 0; j < d->w; j++) {
			int	k = i * d->w + j;
			if (d->map[i][j] == d->o)
				continue;
			dp[k] = (i && j) ? 1 + min(dp[k - d->w], min(dp[k - 1], dp[k - d->w - 1])) : 1;
			if (dp[k] > d->best) {
				d->best = dp[k];
				d->y = i;
				d->x = j;
			}
		}
	free(dp);
	for (int i = d->y - d->best + 1; i <= d->y; i++)
		for (int j = d->x - d->best + 1; j <= d->x; j++)
			d->map[i][j] = d->f;
	return true;
}

static bool	process(FILE *f) {
	t_data	d;
	char	nl;

	if (fscanf(f, "%d%*1[ ]%c%*1[ ]%c%*1[ ]%c%c", &d.h, &d.e, &d.o, &d.f, &nl) != 5 || nl != '\n'
		|| d.h <= 0 || d.e == d.o || d.e == d.f || d.o == d.f
		|| !pr(d.e) || !pr(d.o) || !pr(d.f))
		return false;
	d.map = calloc(d.h + 1, sizeof(char *));
	bool	ok = d.map && read_grid(f, &d) && solve(&d);
	for (int i = 0; ok && i < d.h; i++)
		fprintf(stdout, "%s\n", d.map[i]);
	free_map(d.map);
	return ok;
}

int	main(int ac, char **av) {
	if (ac == 1 && !process(stdin))
		fprintf(stderr, "map error\n");
	for (int i = 1; i < ac; i++) {
		FILE	*f = fopen(av[i], "r");
		if (!f || !process(f))
			fprintf(stderr, "map error\n");
		if (f)
			fclose(f);
	}
	return 0;
}
