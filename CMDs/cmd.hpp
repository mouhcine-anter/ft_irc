#ifndef CMD_HPP
#define CMD_HPP

#include <string>
#include <vector>

struct cmd
{
    std::string command; // KICK - JOIN - MODE
    std::vector<std::string> params; 
    std::vector<std::string> keys; //if needed
    std::string trailing; // for messages and reasons
};

#endif