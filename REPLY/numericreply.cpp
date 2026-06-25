#include "numericreply.hpp"
#include <sstream>
#include <stdexcept>

std::string toString(int code)
{
    std::stringstream ss;
    ss << code;
    return ss.str();
}

std::string NumericReply::formatReply(const std::string& srvrName, int code, const std::string& nick, const std::string& target, const std::string& msg)
{
    std::string result;
    result = ":" + srvrName + " ";
    result += toString(code) + " ";
    result += nick + " ";
    if (!target.empty())
        result += target + " ";
    result += ":" + msg + "\r\n";
    return result;
}