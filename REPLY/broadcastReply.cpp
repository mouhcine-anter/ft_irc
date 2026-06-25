#include "broadcastReply.hpp"

std::string BroadcastReply::formatReply(Client *client, cmd cmd, std::string target)
{
    std::string result;
    result = ":" + client->getNickname() + "!";
    result += client->getUsername() + "@" + client->getHostName() + " ";
    result += cmd.command + " " + target;
    if (!cmd.trailing.empty() && cmd.command != "JOIN")
        result += " " + cmd.trailing ;
    result += "\r\n";
    return result;
}