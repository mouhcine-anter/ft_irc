*This project has been created as part of the 42 curriculum by \<mel-hamm\>, \<manter\>, \<moel-hai\>.*

---

# ft_irc — Internet Relay Chat Server

## Description

ft_irc is IRC server implemented in C++98. The goal is to create a server that communicates over TCP/IP and is compatible with real IRC clients, following the IRC protocol as defined in RFC 2812.

The server handles multiple simultaneous clients using a single `poll()` call for all I/O operations (non-blocking). It supports channel creation, user authentication, private messaging, and channel operator commands. And a bonus IRC bot.

---

## Instructions

### Requirements

- C++ compiler supporting C++98 (`c++` with `-std=c++98`)
- A compatible IRC client (reference client: **LimeChat**)

### Compilation

```bash
make
```
This produces the `ircserv` executable. Other Makefile rules:

```bash
make clean    # remove object files
make fclean   # remove object files and binary
make re       # full recompile
```

### Running the server

```bash
./ircserv <port> <password>
```

- `port` — the port number the server listens on (e.g. `6667`)
- `password` — the connection password clients must provide

Example:
```bash
./ircserv 6667 mypassword
```

### Connecting with LimeChat

1. Open LimeChat → **Server → Add Server**
2. Set **Server** to `127.0.0.1`, **Port** to `6667`, **Password** to your server password
3. Disable SSL
4. Click **Connect**
5. Join a channel with `/join #general`

### Connecting with nc (for testing)

```bash
nc -C 127.0.0.1 6667
PASS mypassword
NICK yournick
USER yournick 0 * :Your Name
JOIN #general
PRIVMSG #general :Hello!
```

### Running the Bot (bonus)

```bash
./ircbot <port> <password>
```

The bot connects to the server on `127.0.0.1` at the given port. Send it a private message saying `Hi bot` and it will respond. Any other message gets a `Huuh??` reply.

---

## Features

### Mandatory
- Multi-client support using non-blocking I/O with `poll()`
- TCP/IP (IPv4) communication
- Client authentication: `PASS`, `NICK`, `USER`
- Channel creation and joining: `JOIN`
- Private messaging to channels and users: `PRIVMSG`
- Channel operator commands:
  - `KICK` — eject a client from a channel
  - `INVITE` — invite a client to a channel
  - `TOPIC` — view or change the channel topic
  - `MODE` — set channel modes: `+i` (invite-only), `+t` (topic restriction), `+k` (key/password), `+o` (operator privilege), `+l` (user limit)

### Bonus
- IRC bot that responds to `Hi bot` with a greeting
- File transfer support (handled via DCC through PRIVMSG, compatible with LimeChat)

---

## Resources

### IRC Protocol References
- [RFC 2812 — IRC Client Protocol](https://www.rfc-editor.org/rfc/rfc2812)
- [Modern IRC Documentation](https://modern.ircdocs.horse/)
### Tools
- [LimeChat IRC Client](http://limechat.net/mac/) — reference client used for testing and evaluation

### AI Usage

Claude.ai was used throughout this project in the following ways:

- **Architecture design** — reasoning through the Command Pattern, class relationships between `Client`, `Channel`, `Server`, and the `ACommand` interface
- **Bug identification** — identifying issues such as dangling `Client*` pointers after disconnect, double-close of file descriptors in the server destructor, and uninitialized parameters.
- **RFC clarification** — querying specific RFC 2812 behavior such as the JOIN 0, numeric reply codes per command, trailing parameter rules, and grammar Syntax.
- **Code review** — reviewing command implementations (JOIN, PRIVMSG, MODE) for logic errors, crash risks, and missing edge cases

All AI-generated content was reviewed, tested, and understood before being included in the project.