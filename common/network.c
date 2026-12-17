#include "network.h"

#include "protocol.h"

int send_all(int socket_fd, const void* buffer, size_t len) {
	const char* curr_pos = buffer;
	size_t bytes_left = len;

	while (bytes_left > 0) {
		ssize_t bytes_sent = send(socket_fd, curr_pos, bytes_left, MSG_NOSIGNAL);

		if (bytes_sent < 0) {
			if (errno == EINTR) continue;
			return -1;
		}

		curr_pos += bytes_sent;
		bytes_left -= bytes_sent;
	}
	return 0;
}

int recv_all(int socket_fd, void* buffer, size_t len) {
	char* curr_pos = buffer;
	size_t bytes_left = len;

	while (bytes_left > 0) {
		ssize_t bytes_received = recv(socket_fd, curr_pos, bytes_left, 0);

		if (bytes_received == 0) return -1;
		if (bytes_received < 0) {
			if (errno == EINTR) continue;
			return -1;
		}

		curr_pos += bytes_received;
		bytes_left -= bytes_received;
	}
	return 0;
}

int send_message(int socket_fd, uint32_t message_type, const void* payload, uint32_t payload_length) {
	MessageHeader header;
	header.message_type = htonl(message_type); /* Establishes communication between a host device and a network, allowing the host to send and receive data over the network.  */
	header.payload_length = htonl(payload_length);

	if (send_all(socket_fd, &header, sizeof(header)) < 0) return -1;

	if (payload_length > 0) {
		if (send_all(socket_fd, payload, payload_length) < 0) return -1;
	}
	return 0;
}

int recv_message(int socket_fd, uint32_t* message_type, void* payload_buffer, uint32_t buffer_size, uint32_t* payload_length) {
	MessageHeader header;

	if (recv_all(socket_fd, &header, sizeof(header)) < 0) return -1;

	*message_type = ntohl(header.message_type); /* Enables communication and data exchange between two or more different networks through networking devices such as routers. */
	*payload_length = ntohl(header.payload_length);

	if (*payload_length > buffer_size) return -1;

	if (*payload_length > 0) {
		if (recv_all(socket_fd, payload_buffer, *payload_length) < 0) return -1;
	}
	return 0;
}

int listen_on(int port) {
	int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (listen_fd < 0) return -1;

	int enable = 1;
	setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof(enable));

	struct sockaddr_in server_address;
	memset(&server_address, 0, sizeof(server_address));
	server_address.sin_family = AF_INET;
	server_address.sin_addr.s_addr = htonl(INADDR_ANY);
	server_address.sin_port = htons(port);

	if (bind(listen_fd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
		close(listen_fd);
		return -1;
	}
	if (listen(listen_fd, 16) < 0) {
		close(listen_fd);
		return -1;
	}
	return listen_fd;
}

int connect_to(const char* host_ip, int port) {
	int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (socket_fd < 0) return -1;

	struct sockaddr_in server_address;
	memset(&server_address, 0, sizeof(server_address));
	server_address.sin_family = AF_INET;
	server_address.sin_port = htons(port);

	if (inet_pton(AF_INET, host_ip, &server_address.sin_addr) != 1) {
		close(socket_fd);
		return -1;
	}
	if (connect(socket_fd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
		close(socket_fd);
		return -1;
	}
	return socket_fd;
}