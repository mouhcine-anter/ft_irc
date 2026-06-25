#ifndef REPLY_HPP
#define REPLY_HPP
#include <iostream>

std::string toString(int code);

class NumericReply
{
    public:
        static std::string formatReply(const std::string& srvrName, int code, const std::string& nick, const std::string& target, const std::string& msg);
    private:
        NumericReply();
};

#endif