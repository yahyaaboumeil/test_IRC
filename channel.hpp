#ifndef    CHANNEL_HPP
#define     CHANNEL_HPP

#include <iostream>
#include <cstdlib>
#include <vector>
#define noLimit=-1

class Client
{
public:
    void send(std::string message);
    int socket_fd;
    std::string nickName;
};


class Channel
{
private:
    std::string _name;
    std::vector<Client*> _vClient;
    std::vector<Client*> _vOperator;
    std::vector<Client*> _vInvitedClients;
    std::string _topic;
    bool _inviteOnly;
    bool _topicRestricted;
    std::string _key;
    int _userLimit;

public:
    Channel();
    void addClient(Client *client);
    void removeClient(Client *client, bool printMSG);
    void broadcast(std::string message, Client *sender);
    void addOperator(Client *client);
    void removeOperator(Client *client);
    bool isOperator(Client *client);
    //     invite only ✅
    // topic restricted ✅
    // password/key ✅
    // now limit ✅
    void setTopic(std::string topic);
    std::string getTopic();
    void setTopicRestricted(bool value);
    bool isTopicRestricted();
    void setInviteOnly(bool value);
    bool isInviteOnly();
    std::string getKey();
    void setKey(std::string key); 
    bool hasKey();
    void setUserLimit(int l);
    int getUserLimit();
    bool hasLimit();
    bool canJoin(Client *client, std::string key);
    void inviteClient(Client *client);
    bool Channel::isInvited(Client *client);
    void kickClient(Channel &channel, Client *sender, Client *target);
};

void handleMode(Channel &channel, std::string mode);

#endif