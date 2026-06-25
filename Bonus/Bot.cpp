#include "Bot.hpp"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <iostream>
#include <cstring>
#include <unistd.h>

Bot::Bot() : sockfd(-1) {}

bool Bot::run(const std::string& ip, int port, std::string pass)
{
    if(!connectToServer(ip, port))
        return false;
    sendMsg("PASS " + pass);
    sendMsg("NICK ircbot");
    sendMsg("USER ircbot 0 * :IRC Bot");
    std::cout << "Connected!" << std::endl;
    recieve();
    return true;
}

bool Bot::recieve()
{
    while(true)
    {
        char buf[512];
        ssize_t bytes = recv(sockfd, buf, sizeof(buf)-1, 0);
        if(bytes == -1)
        {
            std::cout << "Error: can't recieve Data from Server" << std::endl;
            return false;
        }
        if (bytes == 0)
        {
            std::cout << "connection closed" << std::endl;
            return true;
        }
        buf[bytes] = '\0';
        std::string data(buf);
        buffer += data;
        while (buffer.find("\r\n") != std::string::npos)
        {
            std::string line = buffer.substr(0, buffer.find("\r\n"));
            buffer = buffer.substr(buffer.find("\r\n") + 2);
            if (line.find("PING") != std::string::npos)
            {
                sendMsg("PONG" + line.substr(4));
                continue;
            }
            if (line.find("PRIVMSG") != std::string::npos)
            {
                std::string nick = line.substr(1, line.find("!") - 1);
                if (line.find("Hi bot") != std::string::npos)
                    sendMsg("PRIVMSG " + nick + " :Hi " + nick + " :)");
                else
                    sendMsg("PRIVMSG " + nick + " :Huuh??");
            }
        }
    }
    return true;
}

bool Bot::connectToServer(const std::string& ip, int port)
{
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
        return false;

    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = inet_addr(ip.c_str());

    if (connect(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == -1)
        return false;
    return true;
}

void Bot::sendMsg(const std::string& msg)
{
    std::string message = msg + "\r\n";
    send(sockfd, message.c_str(), message.size(), 0);
}

Bot::~Bot()
{
    if (sockfd != -1)
        close(sockfd);
}