#include <stdint.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int process(char *buf) {
	printf("buffer:\n");
	printf(buf);
	return 0;
}

int handle(int fd) {
    uint32_t len;
    char buf[256];

    if (recv(fd, &len, sizeof(len), MSG_WAITALL) != sizeof(len))
        return -1;

    len = ntohl(len);
    if (len > sizeof(buf))
        return -1;

    ssize_t n = recv(fd, buf, len, MSG_WAITALL);
    if (n < 0)
        return -1;

    buf[n] = '\0';
    return process(buf);
}

int main() {
	int fd[2];
	//const char * payload = "payload";
	char payload[256];
	memset(payload, 'A', sizeof(payload));
	//payload[255] = '\0';
	size_t payload_len = strlen(payload)+1;
	uint32_t header = htonl((uint32_t)payload_len);
	socketpair(AF_UNIX, SOCK_STREAM, 0, fd);
	send(fd[0], &header, sizeof(header), 0);
	send(fd[0], payload, payload_len, 0);
	shutdown(fd[0], SHUT_WR);
	return handle(fd[1]) == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
