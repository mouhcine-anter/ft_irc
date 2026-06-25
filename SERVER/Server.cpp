#include "Server.hpp"
#include <netinet/in.h>
#include "../IRCNumerics.hpp"
#include <fcntl.h>
#include <arpa/inet.h>

extern bool running;

void Server::delChannel(std::string channel_name)
{
    availableChannels.erase(channel_name);
}

Server::Server(int port, std::string password) : serverName("ircserv"), server_id(-1), port(port), password(password)
{
    INVITE *invite = new INVITE();
    std::string name = "INVITE";
    cmds[name] = invite;

    TOPIC *topic = new TOPIC();
    name = "TOPIC";
    cmds[name] = topic;
    
    KICK *kick = new KICK();
    name = "KICK";
    cmds[name] = kick;
    
    MODE *mode = new MODE();
    name = "MODE";
    cmds[name] = mode;

    PRIVMSG *privmsj = new PRIVMSG();
    name = "PRIVMSG";
    cmds[name] = privmsj;

    JOIN *join = new JOIN();
    name = "JOIN";
    cmds[name] = join;
}

Server::~Server()
{
    std::map<std::string, Client *>::iterator it;
    for (it = connectedClients.begin(); it != connectedClients.end(); it++)
    {
        close(it->second->getFd());
        delete connectedClients[it->first];
    }

    std::map<std::string, ACommand *>::iterator it2;
    for (it2 = cmds.begin(); it2 != cmds.end(); it2++)
    {
        delete cmds[it2->first];
    }

    std::map<std::string, Channel *>::iterator it3;
    for (it3 = availableChannels.begin(); it3 != availableChannels.end(); it3++)
    {
        delete availableChannels[it3->first];
    }
    if (server_id != -1)
        close(server_id);
}

std::string Server::getServerName()
{
    return serverName;
}

Channel *Server::getChannel(const std::string channel)
{
    if (availableChannels.count(channel))
        return availableChannels[channel];
    return NULL;
}

Client *Server::getClient(const std::string nick)
{
    std::map<std::string, Client *>::iterator it;
    for (it = connectedClients.begin(); it != connectedClients.end(); it++)
    {
        if (it->second->getNickname() == nick)
            return it->second;
    }
    return NULL;
}

bool Server::channelExist(std::string channel)
{
    return availableChannels.count(channel) > 0;
}

bool Server::clientExist(const std::string nick)
{
    return getClient(nick) != NULL;
}

Channel *Server::creatChannel(const std::string newChannelName)
{
    Channel *newChannel = new Channel(newChannelName);
    availableChannels[newChannelName] = newChannel;
    return newChannel;
}

std::string toStr(int clientfd)
{
    std::stringstream ss;
    std::string result;

    ss << clientfd;
    ss >> result;
    return result;
}

int Server::buildSoket()
{
    sockaddr_in address;
    int op;

    server_id = socket(AF_INET, SOCK_STREAM, 0);
    if(server_id == -1)
        return std::cout << "Eroor in soket()" << std::endl, 1;

    op = 1;
    if (setsockopt(server_id, SOL_SOCKET, SO_REUSEADDR, &op, sizeof(op)) == -1)
    {
        return std::cout << "Error in setsockopt()" << std::endl, 1;
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    if (bind(server_id, (sockaddr *)&address, sizeof(address)) == -1)
    { 
        return std::cout << "Error in bind()" << std::endl, 1;
    }
    
    if (listen(server_id, 128) == -1)
    { 
        return std::cout << "Error in listen()" << std::endl, 1;
    }
    if(fcntl(server_id, F_SETFL, O_NONBLOCK) == -1 )
    {
        return std::cout << "Error in fcntl()" << std::endl, 1;
    }
    struct pollfd serverPollfd;
    serverPollfd.fd = server_id;
    serverPollfd.events = POLLIN;
    pollfds.push_back(serverPollfd);

    return 0;
}

int Server::ftNewclient()
{
    sockaddr_in clientAddress;
    socklen_t len = sizeof(clientAddress);
    std::string result;
    int clientfd = accept(
        server_id,
        (sockaddr *)&clientAddress,
        &len
    );

    if (clientfd == -1)
    {
        std::cout << "Error in accept()" << std::endl;
        return (1);
    }

    if(fcntl(clientfd, F_SETFL, O_NONBLOCK) == -1)
    {
        return std::cout << "Error in fcntl()" << std::endl, 1;
    }

    Client *newClient = new Client(clientfd);
    newClient->setHostName(inet_ntoa(clientAddress.sin_addr));
    result = toStr(clientfd);

    connectedClients[result] = newClient;

    struct pollfd fdClientStr;
    fdClientStr.fd = clientfd;
    fdClientStr.events = POLLIN;

    pollfds.push_back(fdClientStr);

    return 0;

}


std::string getTrail(std::string &msg)
{
    size_t i = 0, pos = 0;
    std::string result = "";
    while (i < msg.size() && msg[i] != ':')
        i++;
    pos = i;
    for (; i < msg.size(); i++)
        result += msg[i];
    if (pos)
        msg.erase(pos);
    return result;
}

std::string getCmd(std::string msj)
{
    size_t i = 0;
    std::string result;
    while (i < msj.size())
    {
        if (msj[i] == ' ')
            break;
        else
            result += msj[i];
        i++;
    }
    return result;
}

std::vector<std::string> ftSplit(std::string msj)
{
    std::string word;
    std::vector<std::string> v;
    for(size_t i = 0; i < msj.size(); i++)
    {
        if(msj[i] == ' ')
        {
            if(!word.empty())
                v.push_back(word);
            word.clear();
        }
        else
            word += msj[i];
    }
    if(!word.empty())
        v.push_back(word);
    return v;
}

std::string getArg(std::string msj)
{
    size_t i = 0;
    std::string result;
    while (i < msj.size())
    {
        if (msj[i] == ' ')
            break;
        i++;
    }
    i++;
    while (i < msj.size())
    {   
        result += msj[i];
        i++;
    }
    return result;
}

void Server::handlePass(std::string msj, int fd)
{   
    Client *currclient = connectedClients[toStr(fd)];
    std::string arg = getArg(msj);
    std::string pass;
    for (size_t i = 0; i < arg.size(); i++)
    {
        if (arg[i] == ' ')
            break;
        pass += arg[i];
    }
    if(pass == password)
    {
        currclient->setAuthenticated(true);
        return ;
    }
    currclient->sendMessage(NumericReply::formatReply(serverName, 464, "*", "", "Password incorrect"));
}

bool isSpecial(char c)
{
    return (c == '[' || c == ']' || c == '\\' || c == '`' || 
            c == '_' || c == '^' || c == '{' || c == '|' || c == '}');
}

bool isValidNick(const std::string& nick)
{
    if (nick.size() > 9)
        return false;

    if (!std::isalpha(nick[0]) && !isSpecial(nick[0]))
        return false;
    
    for (size_t i = 1; i < nick.size(); i++)
    {
        char c = nick[i];
        if (!std::isalpha(c) && !std::isdigit(c) && !isSpecial(c) && c != '-')
            return false;
    }
    return true;
}


void Server::handleNick(std::string msj, int fd)
{
    Client *currclient = connectedClients[toStr(fd)];
    if (!currclient->isAuthenticated())
    {
        currclient->sendMessage(NumericReply::formatReply(serverName, 451, "*", "", "You have not registered"));
        return;
    }
    std::string arg = getArg(msj);
    std::string nick;
    for (size_t i = 0; i < arg.size(); i++)
    {
        if (arg[i] == ' ')
            break;
        nick += arg[i];
    }
    if(nick.empty())
    {
        currclient->sendMessage(NumericReply::formatReply(serverName, 431, "*", "", "No nickname given"));
        return ;
    }
    if (!isValidNick(nick))
    {
        currclient->sendMessage(NumericReply::formatReply(serverName, 432, "*", nick, "Erroneous nickname"));
        return;
    }
    std::map<std::string, Client *>::iterator it;
    for(it = connectedClients.begin(); it != connectedClients.end(); it++)
    {
        if(it->second->getNickname() == nick)
        {
            
            currclient->sendMessage(NumericReply::formatReply(serverName, 433, "*", nick, "Nickname is already in use"));
            return;
        }
    }
    currclient->setNickname(nick);
}

void Server::handleUser(std::string msj, int fd)
{

    Client *currclient = connectedClients[toStr(fd)];
    if (!currclient->isAuthenticated())
    {
        currclient->sendMessage(NumericReply::formatReply(serverName, 451, "*", "", "You have not registered"));
        return;
    }
    

    std::string arg = getArg(msj);
    std::vector<std::string> v = ftSplit(arg);
    if (v.size() < 3)
    {
        currclient->sendMessage(NumericReply::formatReply(serverName, 461, currclient->getNickname(), "USER", "Not enough parameters"));
        return;
    }
    std::string result = v[0];
    std::string trail = getTrail(msj);
    if (result.empty() || v.size() < 4)
    {
        currclient->sendMessage(NumericReply::formatReply(serverName, 461, currclient->getNickname(), "USER", "Not enough parameters"));
        return;
    }
    currclient->setUsername(result);
}

void Server::delClinet(int fd)
{
    std::string result = toStr(fd);
    Client *client = connectedClients[result];
    std::vector<std::string> clientChannels = client->getChannels();
    for (size_t i = 0; i < clientChannels.size(); i++)
    {
        if(channelExist(clientChannels[i]))
        {
            Channel *chan = getChannel(clientChannels[i]);
            chan->removeMember(client);
            if(chan->isOP(client))
                chan->removeOperators(client);
        }
    }
    delete client;
    connectedClients.erase(result); 
    std::vector<struct pollfd>::iterator it;
    for (it = pollfds.begin(); it != pollfds.end(); ++it)
    {
        if (it->fd == fd)
        {
            pollfds.erase(it);
            break;
        }
    }
    close(fd);
}

void Server::checkRegistration(Client *currentclient)
{

    if (currentclient->isRegistered())
        return;
    
    if(!(currentclient->getNickname().empty()) && !(currentclient->getUsername().empty()) && (currentclient->isAuthenticated()))
    {
        currentclient->setRegistered(true);
        currentclient->sendMessage(NumericReply::formatReply(serverName, 001, currentclient->getNickname(), "", "Welcome to the IRC server " + currentclient->getNickname()));
        return ;
    }
}

std::vector<std::string> splitByComma(const std::string &s)
{
    std::vector<std::string> result;
    std::string word;
    for (size_t i = 0; i <= s.size(); i++)
    {
        if (i == s.size() || s[i] == ',')
        {
            result.push_back(word);
            word.clear();
        }
        else
            word += s[i];
    }
    return result;
}


struct cmd parseMessage(std::string msg)
{
    struct cmd comand;

    comand.trailing = getTrail(msg);
    std::vector<std::string> tokens = ftSplit(msg);
    size_t size = tokens.size();
    if (!tokens.empty())
        comand.command = tokens[0];
    if (size > 1)
    {
        if (comand.command == "MODE")
        {
            comand.params.push_back(tokens[1]);
            if (tokens.size() > 2)
                comand.params.push_back(tokens[2]);
            for(size_t i = 3; i < tokens.size(); i++)
                comand.keys.push_back(tokens[i]);
        }
        else
        {
            comand.params = splitByComma(tokens[1]);
            if (tokens.size() > 2)
                comand.keys = splitByComma(tokens[2]);
        }
    }
    return comand;
}

int Server::ftGetdata(int fd)
{
    char buffer[1024];
    int res = recv(fd, buffer, 1024, 0);
    if(res == -1)
        return std::cout << "Error in fcntl()" << std::endl, 1;

    if(res > 0)
    {
        Client *currentclient = connectedClients[toStr(fd)];
        std::string sbuffre(buffer, res);
        currentclient->appendBuffer(sbuffre);
        if (currentclient->getBuffer().size() > 4096)
        {
            delClinet(fd);
            return 0;
        }
        size_t pos;
        sbuffre = currentclient->getBuffer();

        while ((pos = sbuffre.find("\r\n")) != std::string::npos || 
            (pos = sbuffre.find("\n")) != std::string::npos)
        {
            std::string message = sbuffre.substr(0, pos); 
            if (message.size() > 510)
                message = message.substr(0, 510);
            size_t skip = (sbuffre[pos] == '\r') ? 2 : 1;
            sbuffre.erase(0, pos + skip);
            currentclient->setBuffer(sbuffre);
            std::string result = getCmd(message);
            if(!currentclient->isAuthenticated() || !currentclient->isRegistered())
            {
                if(result == "PASS")
                {
                    handlePass(message, fd);
                }
                else if (result == "NICK")
                {
                    handleNick(message, fd);
                }
                else if (result == "USER")
                {
                    handleUser(message, fd);
                }
                else
                {
                    if(!sbuffre.empty())
                        currentclient->sendMessage(NumericReply::formatReply(serverName, 451, "*", "", "You have not registered"));
                    return 0;
                }
                checkRegistration(currentclient);
            }
            else
            {
                if (result == "NICK")
                {
                    handleNick(message, fd);
                    continue;
                }
                if (result == "PASS" || result == "USER")
                {
                    currentclient->sendMessage(NumericReply::formatReply(serverName, 462, currentclient->getNickname(), "", "You may not reregister"));
                    continue;
                }
                struct cmd comand;
                comand = parseMessage(message);
                if(cmds.count(comand.command))
                    cmds[comand.command]->execute(connectedClients[toStr(fd)], this, comand);
                else
                {
                    if(!result.empty())
                        currentclient->sendMessage(NumericReply::formatReply(serverName, 421, currentclient->getNickname(),result , "Unknown command"));
                }
            }
        }
    }
    else 
        delClinet(fd);
    return 0;
}

int Server::run()
{
    while (running)
    {
        int ret = poll(&pollfds[0], pollfds.size(), -1);
        if (ret == -1)
        {
            if (!running)
                break;
            return std::cout << "Error in poll()" << std::endl, 1;
        }
        std::vector<struct pollfd>::iterator it;
        for (it = pollfds.begin(); it != pollfds.end(); it++)
        {
            if(it->revents & (POLLHUP | POLLERR))
            {
                delClinet(it->fd);
                break;
            }
            if (it->revents != POLLIN)
                continue;
            else if (it->fd == server_id)
            {
                if (ftNewclient() == 1)
                    return 1;
                break;
            }
            else
            {
                if (ftGetdata(it->fd) == 1)
                    return 1;
                break;
            }
        }
    }
    return 0;
}
