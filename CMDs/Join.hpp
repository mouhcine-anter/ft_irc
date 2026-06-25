#ifndef JOIN_HPP
#define JOIN_HPP
#include "ACommand.hpp"
#include "../CLIENT/Client.hpp"
#include "../CHANNEL/Channel.hpp"
#include "../SERVER/Server.hpp"
#include "../REPLY/numericreply.hpp"
#include "../REPLY/broadcastReply.hpp"

class JOIN : public ACommand
{
    public:
        void execute(Client* client, Server* server, cmd &args);
};

#endif