#include "Topic.hpp"

bool bad_topic(Client* client, Server* server, cmd &args)
{
    std::string msg;
	if (!client->isRegistered() || !client->isAuthenticated())
	{
		msg = NumericReply::formatReply(server->getServerName(), ERR_NOTREGISTERED, client->getNickname(), args.command, "You have not registered");
		client->sendMessage(msg);
		return true;
	}
    else if (args.params.size() < 1)
    {
        msg = NumericReply::formatReply(server->getServerName(), ERR_NEEDMOREPARAMS, client->getNickname(), args.command, "Not enough parameters");
        client->sendMessage(msg);
        return true;
    }
    else if (!server->channelExist(args.params[0]))
	{
		msg = NumericReply::formatReply(server->getServerName(), ERR_NOSUCHCHANNEL, client->getNickname(), args.command, "No such channel");
		client->sendMessage(msg);
		return true;
	}
	Channel* channel = server->getChannel(args.params[0]);
	if (!channel->isMember(client))
    {
        msg = NumericReply::formatReply(server->getServerName(), ERR_NOTONCHANNEL, client->getNickname(), args.command, "you are not in channel");
        client->sendMessage(msg);
        return true;
    }
	else if ((!args.trailing.empty() || !args.keys.empty()) && channel->isTopic() && !channel->isOP(client))
    {
        msg = NumericReply::formatReply(server->getServerName(), ERR_CHANOPRIVSNEEDED, client->getNickname(), args.command, "You're not an operator");
        client->sendMessage(msg);
        return true;
    }
    return (false);
}

void TOPIC::execute(Client* client, Server* server, cmd &args)
{
    if (bad_topic(client, server, args))
        return;
    Channel* channel = server->getChannel(args.params[0]);
	if (!args.keys.empty())
	{
		args.trailing = ":" + args.keys[0];
		channel->setTopic(args.trailing);
		std::string msg = BroadcastReply::formatReply(client, args, args.params[0]);
		channel->broadcast(msg, client, false);
	}
	else if (!args.trailing.empty())
	{
		if (args.trailing.size() == 1)
		{
			channel->setTopic("");
			args.trailing = "";
			std::string msg = BroadcastReply::formatReply(client, args, args.params[0]);
			channel->broadcast(msg, client, false);
		}
		else
		{
			channel->setTopic(args.trailing);
			std::string msg = BroadcastReply::formatReply(client, args, args.params[0]);
			channel->broadcast(msg, client, false);
		}
	}
	else
	{
        if (channel->getTopic().empty())
        {
            std::string msg = NumericReply::formatReply(server->getServerName(), RPL_NOTOPIC, client->getNickname(), channel->getChannelName(), "No topic is set");
            client->sendMessage(msg);
        }
        else
        {
			std::cout << channel->getTopic() << std::endl;
            std::string msg = NumericReply::formatReply(server->getServerName(), RPL_TOPIC, client->getNickname(), channel->getChannelName(), channel->getTopic().erase(0, 1));
            client->sendMessage(msg);
        }
	}
}
