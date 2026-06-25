#include "Invite.hpp"

bool fake_invite(Client* client, Server* server, cmd &args)
{
    std::string msg;
	if (!client->isRegistered() || !client->isAuthenticated())
	{
		msg = NumericReply::formatReply(server->getServerName(), ERR_NOTREGISTERED, client->getNickname(), args.command, "You have not registered");
		client->sendMessage(msg);
		return true;
	}
    else if (args.params.size() < 1 || args.keys.size() < 1)
    {
		msg = NumericReply::formatReply(server->getServerName(), ERR_NEEDMOREPARAMS, client->getNickname(), args.command, "Not enough parameters");
		client->sendMessage(msg);
		return true;
	}
	else if (!server->clientExist(args.params[0]))
	{
		msg = NumericReply::formatReply(server->getServerName(), ERR_NOSUCHNICK, client->getNickname(), args.command, "No such nick");
		client->sendMessage(msg);
		return true;
	}
	else if (!server->channelExist(args.keys[0]))
		return false;
	Channel* channel = server->getChannel(args.keys[0]);
	Client* target_client = server->getClient(args.params[0]);
	if (!channel->isMember(client))
	{
		msg = NumericReply::formatReply(server->getServerName(), ERR_NOTONCHANNEL, client->getNickname(), args.command, "you are not in channel");
		client->sendMessage(msg);
		return true;
	}
	else if (channel->isMember(target_client))
	{
		msg = NumericReply::formatReply(server->getServerName(), ERR_USERONCHANNEL, client->getNickname(), args.command, "target is already in channel");
		client->sendMessage(msg);
		return true;
	}
	else if (channel->isInvite() && !channel->isOP(client))
	{
		msg = NumericReply::formatReply(server->getServerName(), ERR_CHANOPRIVSNEEDED, client->getNickname(), args.command, "you are not channel operator");
		client->sendMessage(msg);
		return true;
	}
	return false;
}


void INVITE::execute(Client* client, Server* server, cmd &args)
{
	if (fake_invite(client, server, args))
		return;
	Channel* channel = server->getChannel(args.keys[0]);
	Client* target_client = server->getClient(args.params[0]);
	if (channel)
		channel->addInvited(target_client);

	std::string msg = NumericReply::formatReply(server->getServerName(), RPL_INVITING, client->getNickname(), args.params[0], args.keys[0]);
    client->sendMessage(msg);

    msg = BroadcastReply::formatReply(client, args, args.params[0] + " " + args.keys[0]);
    target_client->sendMessage(msg);
}