#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <iostream>
#include <vector>
#include <sys/socket.h>

class Client
{
    private:
        std::vector<std::string> channels;
        std::string nickName;
        std::string userName;
        std::string hostName;
        bool authenticated;
        bool registered;
        int fd;
        std::string buffer;

    public:
        Client(int _fd);

        std::string getNickname() const;
        std::string getUsername() const;
        std::string getHostName() const;        
        std::vector<std::string> getChannels() const;        
        bool isAuthenticated() const;
        bool isRegistered() const;
        int getFd() const;
        std::string &getBuffer();
        void setBuffer(const std::string& val);
        void appendBuffer(const std::string &data);

        void setHostName(std::string host);
        void addChannel(std::string channel);
        void clearChannels();
        void removeChannel(const std::string& channel);
        void setNickname(const std::string& nick);
        void setUsername(const std::string& user);
        void setAuthenticated(bool value);
        void setRegistered(bool value);

        void sendMessage(const std::string& message);
};

#endif