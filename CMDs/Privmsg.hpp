#ifndef PRIVMSG_HPP
#define PRIVMSG_HPP
#include "ACommand.hpp"
#include "../CLIENT/Client.hpp"
#include "../CHANNEL/Channel.hpp"
#include "../SERVER/Server.hpp"
#include "../REPLY/numericreply.hpp"
#include "../REPLY/broadcastReply.hpp"

class PRIVMSG : public ACommand
{
    private:
        bool isChannel(std::string target);
    public:
        void execute(Client* client, Server* server, cmd &args);
};

#endif