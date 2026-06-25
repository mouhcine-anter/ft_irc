#include "Bot.hpp"
#include <iostream>
#include <sstream>

int main(int ac, char *av[])
{
    if(ac == 3)
    {
        std::stringstream ss(av[1]);
        std::stringstream ss_pass(av[2]);
        std::string pass;
        int port;
        ss >> port;
        ss_pass >> pass;
        Bot bot;
        if (bot.run("127.0.0.1", port, pass))
            std::cout << "Disconnected!" << std::endl;
    }
    else
        std::cout << "Usage: ./bot <port> <password>" << std::endl;
    return 0;
}
