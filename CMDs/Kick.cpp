#include "Kick.hpp"

void KICK::execute(Client* client, Server* server, cmd &args)
{
    std::string msg;
    if (!client->isRegistered() || !client->isAuthenticated())
    {
        msg = NumericReply::formatReply(server->getServerName(), ERR_NOTREGISTERED, client->getNickname(), args.command, "You have not registered");
        client->sendMessage(msg);
        return;
    }
    if (args.params.size() == 0 || args.keys.size() == 0)
    {
        msg = NumericReply::formatReply(server->getServerName(), ERR_NEEDMOREPARAMS, client->getNickname(), args.command, "Not enough parameters");
        client->sendMessage(msg);
        return;
    }
    for(size_t i = 0; i < args.params.size(); i++)
    {
        if (!server->channelExist(args.params[i]))
        {
            msg = NumericReply::formatReply(server->getServerName(), ERR_NOSUCHCHANNEL, client->getNickname(), args.command, "No such channel");
            client->sendMessage(msg);
            continue;
        }
        Channel *channel = server->getChannel(args.params[i]);
        if (!channel->isMember(client))
        {
            msg = NumericReply::formatReply(server->getServerName(), ERR_NOTONCHANNEL, client->getNickname(), args.command, "you are not in channel");
            client->sendMessage(msg);
            continue;
        }
        if (!channel->isOP(client))
        {
            msg = NumericReply::formatReply(server->getServerName(), ERR_CHANOPRIVSNEEDED, client->getNickname(), args.command, "You're not an operator");
            client->sendMessage(msg);
            continue;
        }
        for(size_t j = 0 ; j < args.keys.size(); j++)
        {
            if(!server->clientExist(args.keys[j]))
            {
                msg = NumericReply::formatReply(server->getServerName(), ERR_NOSUCHNICK, client->getNickname(), args.command, "No such nick/channel");
                client->sendMessage(msg);
                continue;
            }
            Client* target_client = server->getClient(args.keys[j]);
            if (!channel->isMember(target_client))
            {
                msg = NumericReply::formatReply(server->getServerName(), ERR_USERNOTINCHANNEL, client->getNickname(), args.params[i], "target is not in channel");
                client->sendMessage(msg);
                continue;
            }
            std::string reason = (args.trailing.empty() ? ":" + client->getNickname() : "");
            std::string msg = BroadcastReply::formatReply(client, args, args.keys[j] + " from " + args.params[i] + " " + reason);
            channel->broadcast(msg, client, false);
            channel->removeMember(target_client);
            channel->removeOperators(target_client);
            target_client->removeChannel(args.params[i]);
            if(channel->getMembers().size() == 0)
                server->delChannel(args.params[i]);
        }
    }

}