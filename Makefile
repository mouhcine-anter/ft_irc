NAME    = ircserv
BNAME   = ircbot
CXX     = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98

SRCS    = IRC.cpp \
          SERVER/Server.cpp \
          CLIENT/Client.cpp \
          CHANNEL/Channel.cpp \
          CMDs/Join.cpp \
          CMDs/Kick.cpp \
          CMDs/Topic.cpp \
          CMDs/Invite.cpp \
          CMDs/Mode.cpp \
          CMDs/Privmsg.cpp \
          REPLY/numericreply.cpp \
          REPLY/broadcastReply.cpp

SRCS_B  = Bonus/main.cpp Bonus/Bot.cpp
OBJS    = $(SRCS:.cpp=.o)
OBJS_B  = $(SRCS_B:.cpp=.o)

all: $(NAME)

bonus: $(BNAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(NAME) $(OBJS)

$(BNAME): $(OBJS_B)
	$(CXX) $(CXXFLAGS) $(OBJS_B) -o $(BNAME)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(OBJS_B)

fclean: clean
	rm -f $(NAME) $(BNAME)

re: fclean all

.PHONY: all clean fclean re