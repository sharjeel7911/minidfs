#ifndef NETWORK_H
#define NETWORK_H

#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>  // struct sockaddr_in
#include <stddef.h>
#include <stdint.h>
#include <string.h>  // memset
#include <sys/socket.h>
#include <unistd.h>  // close

/*
  Send exactly `len` bytes from `buf` over socket `fd`.
  Keeps calling send() until everything is sent.
  Returns 0 on success, -1 on error.
*/
int send_all(int socket_fd, const void* buffer, size_t len);

/*
  Receive exactly `len` bytes into `buf` from socket `fd`.
  Keeps calling recv() until all bytes have arrived.
  Returns 0 on success, -1 on error or if the other side closed the connection.
*/
int recv_all(int socket_fd, void* buffer, size_t len);

/*
  Send one message: a header followed by `payload_length` bytes of payload.
  Returns 0 on success, -1 on error.
*/
int send_message(int socket_fd, uint32_t message_type, const void* payload, uint32_t payload_length);

/*
  Receive one message. The payload is stored in `payload_buffer` (which has room for `buffer_size` bytes).
  Fills in `message_type` and `payload_length` for the caller.
  Returns 0 on success, -1 on error or if the payload won't fit.
*/
int recv_message(int socket_fd, uint32_t* message_type, void* payload_buffer, uint32_t buffer_size, uint32_t* payload_length);

/*
  Create a socket that listens for connections on `port` (all network interfaces).
  Returns the listening socket's fd, or -1 on error.
*/
int listen_on(int port);

/*
  Connect to the server at `host_ip` (e.g. "127.0.0.1") on `port`.
  Returns the connected socket's fd, or -1 on error.
*/
int connect_to(const char* host_ip, int port);

#endif