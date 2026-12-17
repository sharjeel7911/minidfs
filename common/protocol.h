#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdint.h>

#define CHUNK_SIZE (1024 * 1024) /* 1 MB */
#define MASTER_PORT 9000
#define REPLICATION 2

/*
  What kind of message this is
*/
enum { MSG_ECHO = 1, MSG_STORE_CHUNK, MSG_GET_CHUNK, MSG_DELETE_CHUNK, MSG_OK, MSG_ERROR };

/*
  Sent before every message. Both fields are 4 bytes, so the header is 8 bytes.
*/
typedef struct {
	uint32_t message_type;
	uint32_t payload_length;
} MessageHeader;

#endif