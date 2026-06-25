#ifndef CHANNEL_HPP
#define CHANNEL_HPP
#include <iostream>
#include "../SERVER/Server.hpp"
#include "../CLIENT/Client.hpp"
#include "../REPLY/numericreply.hpp"
#include "../IRCNumerics.hpp"

class Channel
{
    private:
        std::string channelName;
        std::string password;
        std::string topic; // channel subtitle
        size_t capacity; //capacity of user in channel
        bool invite; // i
        bool topicChange; // t
        bool key; // k
        bool limit; // l
        std::vector<Client *> operators;
        std::vector<Client *> members;
        std::vector<Client *> invitedMembers;
    public:
        Channel();
        Channel(std::string chan);

        void broadcast(std::string msg, Client *client, bool skip);
        void addInvited(Client *client);
        void addMember(Client *member);
        void addOperators(Client *op);
        void removeOperators(Client *op);
        void removeMember(Client *member);
        bool accessChecker(std::string key);

        void setInvite(bool value);
        void setTopic(std::string newTopic);
        void setTopicChange(bool value);
        void setKey(bool value, std::string key);
        void setLimit(bool value, int limits);

        std::string getNamesList();
        std::string getChannelName() const;
        std::vector<Client *> getOperators();
        std::vector<Client *> getMembers();
        std::string getTopic();
        size_t getCapacity();
        std::string getChannelMode();

        bool isInvited(Client *client);
        bool isMember(Client *client);
        bool isOP(Client *client);
        bool keyProtected();
        bool isLimited();
        bool isInvite();
        bool isTopic();
};

#endif