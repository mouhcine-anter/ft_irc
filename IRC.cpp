#include "CLIENT/Client.hpp"
#include "CHANNEL/Channel.hpp"
#include "SERVER/Server.hpp"
#include "CMDs/Join.hpp"
#include "CMDs/Mode.hpp"
#include "CMDs/Privmsg.hpp"
#include "CMDs/cmd.hpp"
#include <iostream>
#include <stdlib.h>
#include <csignal>

bool running = true;

void signalHandler(int signum)
{
    signum = signum + 0;
    std::cout << "server is shutting down..." << std::endl;
    running = false;
}

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        std::cout << "Usage: ./ircserv <port> <password>" << std::endl;
        return 1;
    }
    signal(SIGINT, signalHandler);
    signal(SIGQUIT, signalHandler);
    signal(SIGPIPE, SIG_IGN);
    Server server(atoi(argv[1]), argv[2]);
    if (server.buildSoket() == 1)
        return 1;
    return server.run();
}
