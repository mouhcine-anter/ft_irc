#ifndef COMMAND_HPP
#define COMMAND_HPP
#include "cmd.hpp"
#include <iostream>
#include <vector>

class Server;
class Client;
class Channel;

class ACommand
{
    public:
        virtual void execute(Client *client, Server *server, cmd &args) = 0;
        virtual ~ACommand(){};
};

#endif