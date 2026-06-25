// ---- Welcome / Registration replies ----
#define RPL_WELCOME             001
// ---- Channel / NAMES / TOPIC replies ----
#define RPL_TOPIC               332   // channel topic when joining
#define RPL_NOTOPIC             331   // channel has no topic set
#define RPL_NAMREPLY            353   // list of members in a channel
#define RPL_ENDOFNAMES          366   // end of the NAMES list
#define RPL_INVITING            341   // confirms an INVITE was sent
#define RPL_CHANNELMODEIS       324  // current channel modes (MODE query)

// ---- Error replies: parameters / targets ----
#define ERR_NOSUCHNICK          401   // target nick doesn't exist
#define ERR_NOSUCHCHANNEL       403   // channel doesn't exist
#define ERR_CANNOTSENDTOCHAN    404   // can't send to channel
#define ERR_NORECIPIENT         411   // PRIVMSG with no recipient
#define ERR_NOTEXTTOSEND        412   // PRIVMSG with no text
#define ERR_UNKNOWNCOMMAND      421   // command not recognized
#define ERR_NONICKNAMEGIVEN     431   // NICK with no nickname
#define ERR_ERRONEUSNICKNAME    432   // invalid nickname
#define ERR_NICKNAMEINUSE       433   // nickname already taken
#define ERR_USERNOTINCHANNEL    441   // target not in channel (KICK)
#define ERR_NOTONCHANNEL        442   // you're not in that channel
#define ERR_USERONCHANNEL       443   // user already in channel (INVITE)
#define ERR_NEEDMOREPARAMS      461   // missing arguments
#define ERR_ALREADYREGISTRED    462   // re-sending PASS/USER after registered
#define ERR_PASSWDMISMATCH      464   // wrong server password

// ---- Error replies: channel join / modes ----
#define ERR_CHANNELISFULL       471   // +l limit reached
#define ERR_UNKNOWNMODE         472   // unknown mode char
#define ERR_INVITEONLYCHAN      473   // +i and not invited
#define ERR_BADCHANNELKEY       475   // +k wrong key
#define ERR_BADCHANMASK         476
#define ERR_CHANOPRIVSNEEDED    482   // not a channel operator

// ---- Registration state ----
#define ERR_NOTREGISTERED    451   // tried command before registering