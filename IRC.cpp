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

bool isBlanPassword(std:: string password) {

    for (size_t i = 0; i < password.length(); i++) {
        if (!isspace(password[i])) {
            return false;
        }
    }
    return true;
}

int toInt(std::string str)
{
    std::stringstream ss;
    int result;

    ss << str;
    ss >> result;
    return result;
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
    std::string password = argv[2];
    for (size_t i = 0; i < password.size(); i++)
    {
        if (password[i] == ' ')
        {
            std::cerr << "Error: password cannot contain spaces" << std::endl;
            return 1;
        }
    }
    if(isBlanPassword(password)) {
        std::cerr << "Password must not be empty, try again"  << std::endl;;
        return 1;
    }
    std::string str(argv[1]);
    int port = toInt(str);
    if (port <= 0|| port > 65535)
    {
        std::cerr << "Error: invalid port" << std::endl;
        return 1;
    }
    Server server(atoi(argv[1]), argv[2]);
    if (server.buildSoket() == 1)
        return 1;
    return server.run();
}
