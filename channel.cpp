#include "channel.hpp"

Channel::Channel()
{
    _topic = "";
    _key = "";
    _inviteOnly = false;
    _topicRestricted = false;
    _userLimit = -1;
}

bool Channel::isOperator(Client *client)
{
    for (std::vector<Client*>::iterator it = _vOperator.begin(); it != _vOperator.end(); it++)
    {
        if ((*it)->socket_fd == client->socket_fd)
            return true;
    }
    return false;
}

void Channel::addClient(Client *client)
{
    _vClient.push_back(client);
}

void Channel::removeClient(Client *client, bool printMSG)
{
    for (std::vector<Client*>::iterator it = _vClient.begin(); it != _vClient.end(); it++)
    {
        if (*it == client)
        {
            if (printMSG)
                broadcast(client, client->_nickName + "PART" + _name);
            _vClient.erase(it);
            break;
        }
    }
}

void Channel::broadcast(std::string message, Client *sender)
{
    std::string newMessage = "PRIVMSG #" + sender->_nickName + _name + " :" + message;

    for (std::vector<Client*>::iterator it = _vClient.begin(); it != _vClient.end(); it++)
    {
        if ((*it)->socket_fd != sender->socket_fd)
            (*it)->send(newMessage);
    }
}

void Channel::addOperator(Client *client)
{
    _vOperator.push_back(client); 
}

void Channel::removeOperator(Client *client)
{
    for (std::vector<Client*>::iterator it = _vOperator.begin(); it != _vOperator.end(); it++)
    {
        if (*it == client)
        {
            _vOperator.erase(it);  
            break;
        }
    }
}

void Channel::setTopic(std::string topic)
{
    _topic = topic;
}

std::string Channel::getTopic()
{
    return _topic;
}

void Channel::setTopicRestricted(bool value)
{
    _topicRestricted = value;
}

bool Channel::isTopicRestricted()
{
    return _topicRestricted;
}

bool Channel::isInviteOnly()
{
    return _inviteOnly;
}
void Channel::setInviteOnly(bool value)
{
    _inviteOnly = value;
}

std::string Channel::getKey()
{
    return _key;
}

void Channel::setKey(std::string key)
{
    _key = key;
}

bool Channel::hasKey()
{
    return !_key.empty();
}

int Channel::getUserLimit()
{
    return _userLimit;
}

void Channel::setUserLimit(int l)
{
    _userLimit = l;
}

bool Channel::hasLimit()
{
    return _userLimit != -1;
}

void handleMode(Channel &channel, std::string mode, std::string arg)
{
    if (mode == "+i")
        channel.setInviteOnly(true);
    else if (mode == "-i")
        channel.setInviteOnly(false);
    else if (mode == "+k")
        channel.setKey(arg);
    else if (mode == "-k")
        channel.setKey("");
    else if (mode == "+l")
        channel.setUserLimit(std::atoi(arg.c_str()));
    else if (mode == "-l")
        channel.setUserLimit(-1);
}

bool Channel::canJoin(Client *client, std::string key)
{
    if (hasLimit() && _vClient.size() >= (size_t)_userLimit)
        return false;
    if (hasKey() && _key != key)
        return false;
    if (isInviteOnly() && !isInvited(client))
        return false;
    return true;
}

void Channel::inviteClient(Client *client)
{
    _vInvitedClients.push_back(client);
}

bool Channel::isInvited(Client *client)
{
    for (std::vector<client*>::iterator it = _vInvitedClients.begin(); it != _vInvitedClients.end(); it++)
    {
        if (client == *it)
            return true;
    }
    return false;
}

void Channel::removeInvitation(Client *client)
{
    for (std::vector<Client*>::iterator it = _vInvitedClients.begin(); it != _vInvitedClients.end(); it++) 
    {
        if (*it == client)
        {
            _vInvitedClients.erase(it);
            return;
        }
    }
}

void Channel::kickClient(Channel &channel, Client *sender, Client *target)
{
    if (!channel.isOperator(sender))
        return ;
    channel.broadcast(":" + sender->_nickName + " KICK #" + channel.getName() + " " + target->_nickName, sender);
    removeClient(target, false);
    removeOperator(target);
}
