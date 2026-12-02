#include "bsq.h"


int	main(int ac, char **av) {
	if (ac == 1) {
		process(stdin);
	}
	for (int i = 1; av[i]; i++) {
		FILE	*f = fopen(av[i], NULL);
		if (!f || !process(f)) {
			
		}
		close(f);
	}
}