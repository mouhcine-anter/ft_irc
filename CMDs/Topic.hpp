#ifndef TOPIC_HPP
#define TOPIC_HPP

#include "ACommand.hpp"
#include "cmd.hpp"
#include "../CHANNEL/Channel.hpp"
#include "../IRCNumerics.hpp"
#include "../REPLY/numericreply.hpp"
#include "../REPLY/broadcastReply.hpp"


class TOPIC : public ACommand
{
    public:
        void execute(Client* client, Server* server, cmd &args);
};

#endif