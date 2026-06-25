#ifndef BOT_HPP
#define BOT_HPP

#include <string>

class Bot
{
    private:
        int sockfd;
        std::string buffer;
        bool connectToServer(const std::string& ip, int port);
        bool recieve();
        
    public:
        Bot();
        ~Bot();
        bool run(const std::string& ip, int port, std::string pass);
        void sendMsg(const std::string& msg);
};

#endif