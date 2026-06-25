#include "Privmsg.hpp"

bool PRIVMSG::isChannel(std::string target)
{
    return (!target.empty() && target[0] == '#');
}

void PRIVMSG::execute(Client* client, Server* server, cmd &args)
{
    std::string msg;
    if (!client->isRegistered() || !client->isAuthenticated())
    {
        msg = NumericReply::formatReply(server->getServerName(), ERR_NOTREGISTERED, client->getNickname(), "PRIVMSG", "You have not registered");
        client->sendMessage(msg);
        return;
    }
    if (args.params.empty())
    {
        msg = NumericReply::formatReply(server->getServerName(), ERR_NEEDMOREPARAMS, client->getNickname(), "", "Not enough parameters");
        client->sendMessage(msg);
        return;
    }
    if (args.trailing.empty())
    {
        msg = NumericReply::formatReply(server->getServerName(), ERR_NOTEXTTOSEND, client->getNickname(), "", "No text to send");
        client->sendMessage(msg);
        return;
    }
    bool target;  // 1 channel // 0 client
    for (size_t i = 0; i < args.params.size(); i++)
    {
        target = isChannel(args.params[i]);
        if (target)
        {
            if (!server->channelExist(args.params[i]))
            {
                msg = NumericReply::formatReply(server->getServerName(), ERR_NOSUCHCHANNEL, client->getNickname(), args.params[i], "No such channel");
                client->sendMessage(msg);
                continue;
            }
            Channel * channel = server->getChannel(args.params[i]);
            if(!channel->isMember(client))
            {
                msg = NumericReply::formatReply(server->getServerName(), ERR_CANNOTSENDTOCHAN, client->getNickname(), args.params[i], "Cannot send to channel");
                client->sendMessage(msg);
                continue;
            }
            msg = BroadcastReply::formatReply(client, args, channel->getChannelName());
            channel->broadcast(msg, client, 1);
        }
        else
        {
             if (!server->clientExist(args.params[i]))
            {
                msg = NumericReply::formatReply(server->getServerName(), ERR_NOSUCHNICK, client->getNickname(), args.params[i], "No such nick/channel");
                client->sendMessage(msg);
                continue;
            }
            Client *recipient = server->getClient(args.params[i]);
            if(!recipient->isRegistered() || !recipient->isAuthenticated())
            {
                msg = NumericReply::formatReply(server->getServerName(), ERR_NOSUCHNICK, client->getNickname(), "PRIVMSG", "No such nick/channel");
                client->sendMessage(msg);
                continue;
            }
            msg = BroadcastReply::formatReply(client, args, recipient->getNickname());
            recipient->sendMessage(msg);
        }
    }
}