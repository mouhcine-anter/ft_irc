#include "Mode.hpp"
#include <sstream>

int MODE::atoiSafe(const std::string &s)
{
    std::stringstream ss(s);
    int n = 0;
    ss >> n;
    if (n < 0) n = 0;
    return n;
}

void MODE::appendMode(std::string &modes, char &lastSign, bool sign, char c)
{
    char s = sign ? '+' : '-';
    if (s != lastSign)
    {
        modes += s;
        lastSign = s;
    }
    modes += c;
}

void MODE::execute(Client *client, Server *server, cmd &args)
{
    std::string msg;
    if (!client->isRegistered() || !client->isAuthenticated())
    {
        msg = NumericReply::formatReply(server->getServerName(), ERR_NOTREGISTERED, client->getNickname(), "MODE", "You have not registered");
        client->sendMessage(msg);
        return;
    }
    if (args.params.empty())
    {
        msg = NumericReply::formatReply(server->getServerName(), ERR_NEEDMOREPARAMS, client->getNickname(), "MODE", "Not enough parameters");
        client->sendMessage(msg);
        return;
    }
    if(!server->channelExist(args.params[0]))
    {
        msg = NumericReply::formatReply(server->getServerName(), ERR_NOSUCHCHANNEL, client->getNickname(), args.params[0], "No such channel");
        client->sendMessage(msg); 
        return;
    }
    Channel *channel = server->getChannel(args.params[0]);
    if (args.params.size() < 2)
    {
        msg = NumericReply::formatReply(server->getServerName(), RPL_CHANNELMODEIS, client->getNickname(), args.params[0], channel->getChannelMode());
        client->sendMessage(msg);
        return;
    }
    if(!channel->isOP(client))
    {
        msg = NumericReply::formatReply(server->getServerName(), ERR_CHANOPRIVSNEEDED, client->getNickname(), args.params[0], "You're not channel operator");
        client->sendMessage(msg); 
        return;
    }
    bool sign = true;
    std::string appliedModes;
    std::string appliedkeys;
    char lastSign = 0;
    size_t argIdx = 0;
    for(size_t i = 0; i < args.params[1].size(); i++)
    {
        char c = args.params[1][i];
        if (c == '+' || c == '-')
        {
            sign = (c == '+');
            continue;
        }
        if (c == 'i')
        {
            channel->setInvite(sign);
            appendMode(appliedModes, lastSign, sign, 'i');
        }
        else if (c == 't')
        {
            channel->setTopicChange(sign);
            appendMode(appliedModes, lastSign, sign, 't');
        }
                else if (c == 'k')
        {
            if (sign)
            {
                if (argIdx >= args.keys.size() || args.keys[argIdx].empty())
                    continue;
                channel->setKey(true, args.keys[argIdx++]);
                appendMode(appliedModes, lastSign, sign, 'k');
                appliedkeys += " " + args.keys[argIdx - 1];
            }
            else
            {
                channel->setKey(false, "");
                appendMode(appliedModes, lastSign, sign, 'k');
            }
        }
        else if (c == 'o')
        {
            if (argIdx >= args.keys.size() || args.keys[argIdx].empty())
                continue;
            if (!server->clientExist(args.keys[argIdx]))
            {
                msg = NumericReply::formatReply(server->getServerName(), ERR_NOSUCHNICK, client->getNickname(), args.keys[argIdx], "No such nick/channel");
                client->sendMessage(msg);
                continue;
            }
            Client *target = server->getClient(args.keys[argIdx]);
            if (!channel->isMember(target))
            {
                msg = NumericReply::formatReply(server->getServerName(), ERR_USERNOTINCHANNEL, client->getNickname(), args.keys[argIdx], "They aren't on that channel");
                client->sendMessage(msg);
                argIdx++;
                continue;
            }
            if (sign)
                channel->addOperators(server->getClient(args.keys[argIdx]));
            else
                channel->removeOperators(server->getClient(args.keys[argIdx]));
            appendMode(appliedModes, lastSign, sign, 'o');
            appliedkeys += " " + args.keys[argIdx++];
        }
        else if (c == 'l')
        {
            if (sign)
            {
                if (argIdx >= args.keys.size() || args.keys[argIdx].empty())
                    continue;
                channel->setLimit(true, atoiSafe(args.keys[argIdx++]));
                appendMode(appliedModes, lastSign, sign, 'l');
                appliedkeys += " " + args.keys[argIdx - 1];
            }
            else
            {
                channel->setLimit(false, 0);
                appendMode(appliedModes, lastSign, sign, 'l');
            }
        }
        else
        {
            msg = NumericReply::formatReply(server->getServerName(), ERR_UNKNOWNMODE, client->getNickname(), std::string(1, c), "is unknown mode char to me");
            client->sendMessage(msg);
        }
    }
    if (!appliedModes.empty())
    {
        std::string change = args.params[0] + " " + appliedModes + appliedkeys;
        msg = BroadcastReply::formatReply(client, args, change);
        channel->broadcast(msg, client, false);
    }
}