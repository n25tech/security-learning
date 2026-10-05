#include <stdio.h>

/*
 * A daemon accepts messages shaped as [type: 1 byte][length: 2 bytes][payload] over TCP. Documentation is sparse.
*/

int main() {
	printf("tcp parser\n");
}
