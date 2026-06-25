#include "Channel.hpp"
#include <sstream>
#include <algorithm>
#include "../REPLY/numericreply.hpp"

Channel::Channel(){}

Channel::Channel(std::string chan)
{
    channelName = chan;
    invite = false;
    topicChange = false;
    key = false;
    limit = false;
    capacity = 0;
}

void Channel::broadcast(std::string msg, Client *client, bool skip)
{
    for (size_t i = 0; i < members.size(); i++)
    {
        if (skip && members[i]->getFd() == client->getFd())
            continue;
        members[i]->sendMessage(msg);
    }
}

void Channel::addInvited(Client *invited)
{
    invitedMembers.push_back(invited);
}

void Channel::addMember(Client *member)
{
    members.push_back(member);
}

void Channel::addOperators(Client *op)
{
    operators.push_back(op);
}

void Channel::removeOperators(Client *op)
{
    std::vector<Client *>::iterator it = std::find(operators.begin(), operators.end(), op);
    if (it != operators.end())
        operators.erase(it);
}

void Channel::removeMember(Client *op)
{
    std::vector<Client *>::iterator it = std::find(members.begin(), members.end(), op);
    if (it != members.end())
        members.erase(it);
}

bool Channel::accessChecker(std::string key)
{
    return (key == password);
}

void Channel::setInvite(bool value)
{
    invite = value;
}
void Channel::setTopic(std::string newTopic)
{
    topic = newTopic;
}
void Channel::setTopicChange(bool value)
{
    topicChange = value;
}
void Channel::setKey(bool value, std::string newKey)
{
    this->key = value;
    this->password = value ? newKey : "";
}
void Channel::setLimit(bool value, int limits)
{
    limit = value;
    capacity = value ? (size_t)limits : 0;
}

std::string Channel::getNamesList()
{
    std::stringstream ss;
    for (size_t i = 0; i < members.size(); ++i) {
        if (i != 0)
            ss << " ";
        if(std::find(operators.begin(), operators.end(), members[i]) != operators.end())
            ss<< "@";
        ss << members[i]->getNickname();
    }
    return ss.str();
}

std::string Channel::getChannelName() const
{
    return channelName;
}

std::string Channel::getTopic()
{
    return topic;
}

size_t Channel::getCapacity()
{
    return capacity;
}

std::vector<Client *> Channel::getOperators()
{
    return operators;
}

std::vector<Client *> Channel::getMembers()
{
    return members;
}

std::string Channel::getChannelMode()
{
    std::string mode;
    std::string params;
    if(invite) mode += 'i';
    if(topicChange) mode += 't';
    if(key)
    {
        mode += 'k';
        params += " *";
    }
    if(limit)
    {
        mode += 'l';
        params += " " + toString(capacity);
    }
    if (mode.empty())
        return "+";
    return "+" + mode + params;
}

bool Channel::isInvited(Client *client)
{
    if(std::find(invitedMembers.begin(), invitedMembers.end(), client) != invitedMembers.end())
        return true;
    return false;
}

bool Channel::isMember(Client *client)
{
    if (std::find(members.begin(), members.end(), client) != members.end())
        return true;
    return false;
}

bool Channel::isOP(Client *client)
{
    if (std::find(operators.begin(), operators.end(), client) != operators.end())
        return true;
    return false;
}

bool Channel::keyProtected()
{
    return key;
}

bool Channel::isLimited()
{
    return limit;
}

bool Channel::isInvite()
{
    return invite;
}

bool Channel::isTopic()
{
    return topicChange;
}

