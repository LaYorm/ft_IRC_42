*This project has been created as part of the 42 curriculum by yorimek, <teammate_login>.*
 
# ft_irc
 
An IRC server written in C++98. It accepts several clients at the same time, relays their messages, and handles channels and the usual IRC commands, all with a single non-blocking `poll()` loop.
 
## Description
 
ft_irc is a 42 Paris project whose goal is to rebuild the core of an Internet Relay Chat server from scratch, without any networking library. A real IRC client (irssi, WeeChat, HexChat...) can connect to it, authenticate with a password, join channels and talk with other users.
 
The project was done in a team of two:
 
- **Server and networking (yorimek)**: socket setup, the `poll()` event loop, client lifecycle (connection, disconnection), and sending and receiving messages.
- **Parsing and commands (teammate)**: splitting incoming messages into prefix, command and parameters, and the implementation of the IRC commands (`PRIVMSG`, `MODE`, `TOPIC`...).
 
### Key technical points
 
- **Single `poll()`**: one call monitors the listening socket and every client socket. There is no fork and no thread.
- **Non-blocking I/O**: all sockets are set to non-blocking mode, so a slow client never freezes the server.
- **Per-client input buffer**: TCP is a stream, not a sequence of messages. Data read from a client is appended to that client's buffer, and a command is processed only once a full line (ending with `\r\n`) is available. This handles messages split across several reads, and several messages received in one read.
- **Per-client state**: each client has its own socket, buffer, authentication state and nickname.
- **C++98**: the code compiles with `-Wall -Wextra -Werror -std=c++98`.
 
## Requirements
 
- A Linux or macOS machine
- `make`
- A C++ compiler supporting C++98 (`c++`, `g++` or `clang++`)
 
## Build
 
```
make
```
 
Other Makefile rules:
 
| Rule | Effect |
| --- | --- |
| `make` | Build the `ircserv` executable |
| `make clean` | Remove object files |
| `make fclean` | Remove object files and the executable |
| `make re` | Rebuild everything |
 
## Usage
 
```
./ircserv <port> <password>
```
 
- `<port>`: the port the server listens on (for example `6667`).
- `<password>`: the password every client must provide to connect.
 
Example:
 
```
./ircserv 6667 mypassword
```
 
### Connecting with a client
 
With **irssi**:
 
```
irssi
/connect 127.0.0.1 6667 mypassword
```
 
With **netcat** (useful to test raw messages; use `Ctrl+V Ctrl+M` to type `\r`, or use `-C` where available):
 
```
nc -C 127.0.0.1 6667
PASS mypassword
NICK alice
USER alice 0 * :Alice
JOIN #general
PRIVMSG #general :Hello everyone
```
 
### Testing partial messages
 
To check that the per-client buffer works, send a command in several pieces:
 
```
printf 'PRIVMSG #general :hel' | nc -C 127.0.0.1 6667
```
 
or, in an interactive `nc` session, use `Ctrl+D` to send the data in fragments. The server must wait for the end of the line before executing the command.
 
## Supported commands
 
| Command | Purpose |
| --- | --- |
| `PASS` | Provide the connection password |
| `NICK` | Set or change the nickname |
| `USER` | Set the username and real name |
| `JOIN` | Join a channel (create it if it does not exist) |
| `PRIVMSG` | Send a message to a user or a channel |
| `TOPIC` | View or change the topic of a channel |
| `MODE` | Change channel modes |
| `KICK` | Remove a user from a channel |
| `INVITE` | Invite a user to a channel |
| `QUIT` | Disconnect from the server |
 
### Channel modes (`MODE`)
 
| Mode | Effect |
| --- | --- |
| `i` | Invite-only channel |
| `t` | Only operators can change the topic |
| `k` | Channel key (password) |
| `o` | Give or take operator privilege |
| `l` | Limit the number of users |
 
## Project structure
 
```
.
├── Makefile
├── README.md
├── includes/      # headers
└── srcs/          # sources
```
 
## Resources
 
- [RFC 1459](https://datatracker.ietf.org/doc/html/rfc1459): Internet Relay Chat Protocol
- [RFC 2812](https://datatracker.ietf.org/doc/html/rfc2812): IRC Client Protocol
- [Modern IRC Client Protocol](https://modern.ircdocs.horse/)
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)
- `man 2 poll`, `man 2 socket`, `man 2 fcntl`, `man 2 recv`, `man 2 send`
 
## Authors
 
- yorimek: [GitHub](https://github.com/LaYorm)
- <teammate_login>
 
