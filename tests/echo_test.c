#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common/network.h"
#include "../common/protocol.h"

#define TEST_PORT 9100

int main(void) {
	/*
	  Open the listening socket BEFORE fork, so the port is ready
	  by the time the client tries to connect.
	*/
	int listen_fd = listen_on(TEST_PORT);
	if (listen_fd < 0) {
		perror("listen_on");
		return 1;
	}

	pid_t pid = fork();

	if (pid == 0) {
		/* ---- CHILD: acts as the server ---- */
		int client_fd = accept(listen_fd, NULL, NULL);
		if (client_fd < 0) {
			perror("accept");
			return 1;
		}

		char buffer[1024];
		uint32_t message_type;
		uint32_t payload_length;

		if (recv_message(client_fd, &message_type, buffer, sizeof(buffer), &payload_length) == 0) {
			/* Echo it straight back */
			send_message(client_fd, message_type, buffer, payload_length);
		}

		close(client_fd);
		return 0;
	}

	/* ---- PARENT: acts as the client ---- */
	int socket_fd = connect_to("127.0.0.1", TEST_PORT);
	if (socket_fd < 0) {
		perror("connect_to");
		return 1;
	}

	const char* text = "hello dfs";
	if (send_message(socket_fd, MSG_ECHO, text, strlen(text) + 1) < 0) {
		printf("FAILED: send_message\n");
		return 1;
	}

	char reply[1024];
	uint32_t reply_type;
	uint32_t reply_length;

	if (recv_message(socket_fd, &reply_type, reply, sizeof(reply), &reply_length) < 0) {
		printf("FAILED: recv_message\n");
		return 1;
	}

	printf("got back: type=%u length=%u text=\"%s\"\n", reply_type, reply_length, reply);

	if (strcmp(text, reply) == 0)
		printf("PASS: reply matches what was sent\n");
	else
		printf("FAIL: reply is different\n");

	close(socket_fd);
	close(listen_fd);
	wait(NULL);
	return 0;
}