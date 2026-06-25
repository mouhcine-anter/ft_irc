#include "Join.hpp"
#include "../IRCNumerics.hpp"

void JOIN::execute(Client* client, Server* server, cmd &args)
{
    std::string msg;
    if (!client->isRegistered() || !client->isAuthenticated())
    {
        msg = NumericReply::formatReply(server->getServerName(), ERR_NOTREGISTERED, client->getNickname(), "JOIN", "You have not registered");
        client->sendMessage(msg);
        return;
    }
    if (args.params.empty())
    {
        msg = NumericReply::formatReply(server->getServerName(), ERR_NEEDMOREPARAMS, client->getNickname(), "", "Not enough parameters");
        client->sendMessage(msg);
        return;
    }
    if (args.params.size() == 1 && args.params[0] == "0")
    {
        std::vector<std::string> clientChannels = client->getChannels();
        for (size_t i = 0; i < clientChannels.size(); i++)
        {
            if (server->channelExist(clientChannels[i]))
            {
                Channel *channel = server->getChannel(clientChannels[i]);
                channel->removeMember(client);
                channel->removeOperators(client);
            }
        }
        client->clearChannels();
        return;
    }
    for (size_t i = 0; i < args.params.size(); i++)
    {
        if (args.params[i][0] != '#' || args.params[i].size() > 50)
        {
            msg = NumericReply::formatReply(server->getServerName(), ERR_BADCHANMASK, client->getNickname(), args.params[i], "Bad Channel Mask");
            client->sendMessage(msg);
            continue;
        }
        if(!server->channelExist(args.params[i]))
        {
            Channel * channel = server->creatChannel(args.params[i]);
            channel->addMember(client);
            channel->addOperators(client);
            client->addChannel(args.params[i]);
            msg = BroadcastReply::formatReply(client, args, channel->getChannelName());
            channel->broadcast(msg, client, 0);
            msg = NumericReply::formatReply(server->getServerName(), RPL_NAMREPLY, client->getNickname() + " =", channel->getChannelName(), channel->getNamesList());
            client->sendMessage(msg);
            msg = NumericReply::formatReply(server->getServerName(), RPL_ENDOFNAMES, client->getNickname(), channel->getChannelName(), "End of /NAMES list");
            client->sendMessage(msg);
            continue;
        }
        Channel *channel = server->getChannel(args.params[i]);
        if (channel->isMember(client))
            continue;
        if(channel->isInvite() && !channel->isInvited(client))
        {
            msg = NumericReply::formatReply(server->getServerName(), ERR_INVITEONLYCHAN, client->getNickname(), channel->getChannelName(), "Cannot join channel (+i)");
            client->sendMessage(msg);
            continue;
        }
        std::string key = (i < args.keys.size()) ? args.keys[i] : "";
        if(channel->keyProtected()&& !channel->accessChecker(key))
        {
            msg = NumericReply::formatReply(server->getServerName(), ERR_BADCHANNELKEY, client->getNickname(), channel->getChannelName(), "Cannot join channel (+k)");
            client->sendMessage(msg);
            continue;
        }
        if (channel->isLimited() && channel->getMembers().size() >= channel->getCapacity())
        {
            msg = NumericReply::formatReply(server->getServerName(), ERR_CHANNELISFULL, client->getNickname(), channel->getChannelName(), "Cannot join channel (+l)");
            client->sendMessage(msg);
            continue;
        }
        channel->addMember(client);
        client->addChannel(args.params[i]);
        msg = BroadcastReply::formatReply(client, args, channel->getChannelName());
        channel->broadcast(msg, client, 0);
        if(!channel->getTopic().empty())
        {
            msg = NumericReply::formatReply(server->getServerName(), RPL_TOPIC, client->getNickname(), channel->getChannelName(), channel->getTopic());
            client->sendMessage(msg);
        }
        msg = NumericReply::formatReply(server->getServerName(), RPL_NAMREPLY, client->getNickname() + " =", channel->getChannelName(), channel->getNamesList());
        client->sendMessage(msg);
        msg = NumericReply::formatReply(server->getServerName(), RPL_ENDOFNAMES, client->getNickname(), channel->getChannelName(), "End of /NAMES list");
        client->sendMessage(msg);
    }
}