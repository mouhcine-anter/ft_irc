# ft_irc

> A fully working **IRC server** written in C++98 — it speaks the real IRC protocol, so you can connect with an actual IRC client, join channels, chat, and run channel-operator commands. A 1337 (42 Network) project.

![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Protocol](https://img.shields.io/badge/protocol-IRC-1E90FF?style=flat-square)
![Sockets](https://img.shields.io/badge/TCP-sockets-444444?style=flat-square)
![1337](https://img.shields.io/badge/1337-42%20Network-000000?style=flat-square)

## Overview

ft_irc implements an **IRC server** from scratch: it listens on a TCP port, accepts many clients at once over a single **non-blocking** event loop (`poll`), parses the IRC protocol, and routes messages between users and channels — replying with the correct **numeric codes** so standard IRC clients (e.g. irssi, HexChat) work against it. Authentication is handled with a connection password.

## Features

**Connection & auth**
- `PASS`, `NICK`, `USER` registration handshake with a server password.
- Multiple simultaneous clients handled with a single `poll()` loop — no blocking, no busy-waiting.

**Messaging**
- `PRIVMSG` — direct messages between users and to channels.
- Proper **numeric replies** (`IRCNumerics.hpp`) and broadcast replies to channels.

**Channels & operators**
- `JOIN`, `PART`, `TOPIC`
- Operator commands: `KICK`, `INVITE`, `TOPIC`, and `MODE` with the required channel modes:
  - `i` invite-only · `t` topic restricted to operators · `k` channel key (password) · `o` grant/revoke operator · `l` user limit

**Bonus**
- A **bot** (`Bonus/`) that connects as a client and responds to commands.

## Build & run

```bash
git clone https://github.com/mouhcine-anter/ft_irc.git
cd ft_irc
make
./ircserv <port> <password>
```
Then connect with any IRC client:
```text
/connect 127.0.0.1 <port>
/pass <password>
/nick mouhcine
/join #42
```

## Repository layout

```
SERVER/    the poll() event loop, connection handling
CLIENT/    per-client state (nick, user, buffers)
CHANNEL/   channel state, members, modes, topic
CMDs/      one class per command (Join, Kick, Invite, Topic, Mode, Privmsg…)
REPLY/     numeric replies and channel broadcasts
Bonus/     the IRC bot
```

## What I learned

- **Network programming**: TCP sockets, `poll()`-based multiplexing, non-blocking I/O.
- Parsing a real **text protocol** and handling partial/buffered messages.
- Designing clean **OOP** with a command pattern (one class per IRC command).
- Managing shared server state: clients, channels, operator privileges, and modes.

## Tech

`C++98` · `TCP sockets` · `poll()` · `IRC protocol` · `OOP` · `Make`

---

**Author:** Mouhcine Anter
[LinkedIn](https://www.linkedin.com/in/mouhcine-anter-bb9b712b6/) · [GitHub](https://github.com/mouhcine-anter)

<sub>Built as part of the 1337 (42 Network) curriculum.</sub>
