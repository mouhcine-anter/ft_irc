#ifndef SERVER_HPP
#define SERVER_HPP
#include "../CLIENT/Client.hpp"
#include "../CHANNEL/Channel.hpp"
#include "../CMDs/ACommand.hpp"
#include "../CMDs/Invite.hpp"
#include "../CMDs/Topic.hpp"
#include "../CMDs/Kick.hpp"
#include "../CMDs/Mode.hpp"
#include "../CMDs/Privmsg.hpp"
#include "../CMDs/Join.hpp"
#include "../CMDs/cmd.hpp"
#include "../REPLY/numericreply.hpp"

#include <map>
#include <vector>
#include <algorithm>
#include <sstream> 
#include <poll.h>
#include <unistd.h>
class Server
{
    private:
        std::string serverName;
        int server_id; 
        int port;
        std::string password;
        std::vector<struct pollfd> pollfds;
        std::map<std::string, ACommand *> cmds;
        std::map<std::string, Client *> connectedClients;
        std::map<std::string, Channel *> availableChannels;
    public:
        Server(int port, std::string password);
        ~Server();
        int buildSoket();
        int run();
        int ftNewclient();
        int ftGetdata(int fd);
        void handlePass(std::string msj, int fd);
        void handleNick(std::string msj, int fd);
        void handleUser(std::string msj, int fd);
        void delClinet(int fd);
        void delChannel(std::string channel_name);
        void checkRegistration(Client *currentclient);

        std::string getServerName();
        Channel *getChannel(const std::string channel);
        Client *getClient(const std::string client);
        
        Channel *creatChannel(const std::string newChannelName);
        
        bool channelExist(std::string channel);
        bool clientExist(const std::string client);
};

#endif