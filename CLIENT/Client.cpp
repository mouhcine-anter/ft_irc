#include "Client.hpp"

Client::Client(int _fd)
{
    fd = _fd;
    authenticated = false;
    registered = false;
}

std::string Client::getNickname() const
{
    return nickName;
}
std::vector<std::string> Client::getChannels() const
{
    return channels;
}

std::string Client::getUsername() const
{
    return userName;
}

std::string Client::getHostName() const
{
    return hostName;
}

bool Client::isAuthenticated() const
{
    return authenticated;
}

bool Client::isRegistered() const
{
    return registered;
}

int Client::getFd() const
{
    return fd;
}

void Client::addChannel(std::string channel)
{
    channels.push_back(channel);
}

void Client::setNickname(const std::string &nick)
{
    nickName = nick;
}

void Client::setHostName(std::string host)
{
    hostName = host;
}

void Client::setUsername(const std::string &user)
{
    userName = user;
}

void Client::setAuthenticated(bool value)
{
    authenticated = value;
}
void Client::setRegistered(bool value)
{
    registered = value;
}

void Client::removeChannel(const std::string& channel)
{
    std::vector<std::string>::iterator it = std::find(channels.begin(), channels.end(), channel);
    if (it != channels.end())
        channels.erase(it);
}
void Client::sendMessage(const std::string& message)
{
    send(fd, message.c_str(), message.size(), 0);
}

void Client::clearChannels()
{
    channels.clear();
}

std::string &Client::getBuffer()
{
    return buffer;
}

void Client::setBuffer(const std::string& val)
{
    buffer = val;
}

void Client::appendBuffer(const std::string &data)
{
    buffer.append(data);
}