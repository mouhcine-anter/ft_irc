#ifndef BROADCST_HPP
#define BROADCST_HPP
#include <iostream>
#include "../CLIENT/Client.hpp"
#include "../CMDs/cmd.hpp"

class BroadcastReply
{
    private:
        BroadcastReply();
    public:
        static std::string formatReply(Client *client, cmd cmd, std::string target);
};

#endif