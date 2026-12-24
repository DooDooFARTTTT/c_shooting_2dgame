# Sending player and bullet data from C to Python

## The basic idea

C and Python do not share a `Player` object just because both programs know about its fields. They communicate by sending bytes over a socket. The sender must turn the fields into a defined message format; the receiver reads those bytes and interprets that same format.

This project uses UDP:

1. The Python program binds a UDP socket to port `10000`.
2. The C program sends a datagram to that address and port using `sendto`.
3. Python receives the datagram with `recvfrom`.

UDP is lightweight, but it does not guarantee delivery or ordering. That is often acceptable for frequent position updates, where a newer update replaces an older one.

## What the current code sends

The active client sends a fixed-size binary player snapshot, not the C `Player` struct itself and not a text string. Both sides use this 40-byte layout:

| Offset | Field | Type |
| --- | --- | --- |
| 0 | UTF-8 name, zero-padded | 16 bytes |
| 16 | X position | 32-bit float |
| 20 | Y position | 32-bit float |
| 24 | X speed | 32-bit float |
| 28 | Y speed | 32-bit float |
| 32 | direction in degrees | 32-bit float |
| 36 | hit points | 32-bit integer |

Python uses the `'<16sfffffi'` format: the `<` means little-endian, with standard field sizes and no padding. C copies each field into the same offsets. Keep both implementations in sync when changing this layout.

The server keys players by the sender's `(IP, port)` pair and forwards each snapshot to the other known clients. It does not echo a client's own snapshot back to that client. The C game checks for incoming data without blocking its game loop; it draws a remote snapshot only when a complete one is available.

Python validates the datagram length and player-name encoding. Invalid packets are reported and ignored instead of stopping the server.

For a human-readable protocol while experimenting, one possible text format is:

```text
PLAYER,Lore,1.0000,1.0000,12.0000,8.0000
```

The fields are message type, name, speed X, speed Y, position X, and position Y. C can build this with `snprintf`; Python can decode it, split on commas, and convert numeric strings with `float()`. Text is easy to inspect while learning, though it uses more bytes than a compact binary message.

## Python “structs”

There are two different ideas that can be called a struct:

- **A C `struct`**, such as `Player`, groups fields in C memory. Its memory layout may include padding and is not automatically a portable network format.
- **Python’s `struct` module** packs and unpacks fixed-size binary values, such as floats and integers. It is not required for the text messages above. To use it, both sides must agree on each field’s type, byte order, and exact layout.

Python can also represent parsed player data with a dictionary or a `dataclass`. Those are convenient in-memory Python objects; they do not, by themselves, define how bytes travel over the network.

## Python socket object and address

In Python, `socket.socket(...)` creates a socket object. For this project:

```python
socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
```

- `AF_INET` selects IPv4 addresses.
- `SOCK_DGRAM` selects UDP datagrams.
- `bind(("0.0.0.0", 10000))` makes Python listen on UDP port `10000` on its available IPv4 interfaces. For a local-only listener, use `"127.0.0.1"` instead.

Python does not expose the C `sockaddr_in` structure directly. Instead, `recvfrom(1024)` returns a pair:

```python
data, addr = server.recvfrom(1024)
```

- `data` is a `bytes` object containing the datagram payload.
- `addr` is an address tuple such as `("127.0.0.1", 53124)`: the sender's IP address and UDP port.

You can pass that same tuple to `sendto` to reply to the sender. This is how Python can reply to C even though C did not explicitly bind a port: after C sends its first datagram, Python learns C's temporary return address from `addr`.

Python text and network bytes are different types. Convert text to bytes before sending, and bytes back to text after receiving:

```python
payload = "Hello from Python".encode("utf-8")
server.sendto(payload, addr)

text = data.decode("utf-8")
```

For a UDP socket, use `sendto(payload, addr)`. `sendall` is for stream sockets such as TCP and is not the right operation here.

## Replying from Python to C

A simple request-and-reply flow can be used for a separate test:

1. C sends a datagram to Python's port `10000` with `sendto`.
2. Python receives it with `recvfrom`; the returned `addr` identifies that C socket.
3. Python formats its values as text, encodes the text to bytes, and replies with `sendto(reply_bytes, addr)`.
4. C receives the reply with `recvfrom` on the same socket it used to send.

For example, Python can build a text message with an f-string. Values such as `speedx` and `posx` are automatically converted to text:

```python
reply = f"Player:{nomePlayer},speedx:{speedx},posx:{posx},posy:{posy}"
server.sendto(reply.encode("utf-8"), addr)
```

On the C side, receive into a character buffer and add a null terminator before printing it with `%s`:

```c
char buffer[BUF_SIZE];
int received = recvfrom(sock, buffer, sizeof(buffer) - 1, 0, NULL, NULL);

if (received == SOCKET_ERROR) {
    printf("recvfrom failed: %d\n", WSAGetLastError());
} else {
    buffer[received] = '\0';
    printf("Python replied: %s\n", buffer);
}
```

`recvfrom` blocks until a datagram arrives. In the current game, Python's server receives updates and forwards them only to other clients; it does not send a reply to the same client. The C side therefore polls for replies rather than waiting inside `recvfrom`. Start Python before C: if C sends before Python has bound its port, that first UDP datagram can be lost.

## Bullets: send spawn events

For bullets with constant velocity, clients do not need a position update every frame. Send a spawn message once with enough information to simulate the bullet:

- a unique bullet ID;
- starting position;
- direction and speed (or velocity X/Y);
- server timestamp or tick;
- lifetime, if applicable.

Each client can calculate position as `start_position + velocity * elapsed_time`. Send a despawn/hit event or use the lifetime to remove the bullet. The server should remain authoritative for hits and damage; client-side movement is useful for display and prediction.

Because UDP can drop a spawn message, a client may miss a bullet. For important events, use a reliable delivery mechanism or periodically send a state snapshot to resynchronize. IDs help clients recognize repeated events and avoid creating the same bullet twice.

## Useful functions and fields in this project

- C `WSAStartup`, `socket`, and `sendto`: initialize Winsock, create the UDP socket, and send a datagram.
- C `snprintf`: format selected struct fields into a text message.
- C `strlen`: determine how many message characters to send, excluding the string terminator.
- Python `socket.socket`, `bind`, and `recvfrom`: create the UDP receiver, listen on a port, and receive a datagram.
- Python `decode`: convert received bytes to text before parsing.

For a remote VPN peer, send to that peer’s VPN IP rather than `127.0.0.1`, and ensure the firewall permits the UDP port.
