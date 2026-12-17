#include <stdio.h>

#include "../common/protocol.h"

int main(void) {
	printf("Master starting on port %d, chunk size %d\n", MASTER_PORT, CHUNK_SIZE);
	return 0;
}