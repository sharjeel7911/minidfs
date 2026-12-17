# Mini-DFS

A small, GFS-inspired distributed file system written in C. It is a learning project that shows Operating Systems concepts: sockets, processes, threads, and replication.

The idea: split a file into fixed-size chunks, store the chunks (with copies) on several storage servers, and have a master keep track of where each chunk lives.

## Status

Early stage. What exists today:

- A framed message protocol over TCP (`common/protocol.h`, `common/network.c`)
  - 8-byte header (`message_type`, `payload_length`) followed by the payload
  - `send_all` / `recv_all` helpers that handle partial reads and writes
  - `listen_on` / `connect_to` for setting up sockets
- A `master` stub that prints its configuration
- An echo test that checks the protocol end to end

Not implemented yet: chunk servers, metadata tracking in the master, and the client.

## Configuration

Set in `common/protocol.h`:

| Setting       | Value  |
|---------------|--------|
| `CHUNK_SIZE`  | 1 MB   |
| `MASTER_PORT` | 9000   |
| `REPLICATION` | 2      |

## Layout

```
common/   shared networking code and protocol definitions
master/   master server (metadata)
tests/    tests
zump/     design notes and reference papers (GFS)
```

## Build and test

```sh
make                # builds master/master and tests/echo_test
./tests/echo_test   # sends a message over loopback and checks the echo
make clean
```

Requires `gcc` and a POSIX system (developed on Linux).

## Planned design

- **Master**: stores file-to-chunk and chunk-to-server metadata
- **Chunk servers**: store chunk data and serve it to clients
- **Client**: uploads files by splitting them into chunks, and downloads them by reassembling the chunks

See `zump/dfs.md` for the full design notes.
