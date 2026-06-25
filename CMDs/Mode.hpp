#ifndef MODE_HPP
#define MODE_HPP
#include "ACommand.hpp"
#include "../CLIENT/Client.hpp"
#include "../CHANNEL/Channel.hpp"
#include "../SERVER/Server.hpp"
#include "../REPLY/numericreply.hpp"
#include "../REPLY/broadcastReply.hpp"

class MODE : public ACommand
{
    private:
        void appendMode(std::string &modes, char &lastSign, bool sign, char c);
        int atoiSafe(const std::string &s);
    public:
        void execute(Client* client, Server* server, cmd &args);
};

#endif