#include "../include/Channel.hpp"
#include "../include/Client.hpp"
#include <algorithm>
#include <cstdlib>
#include <sstream>

Channel::Channel(): _limit(0), _inviteOnly(false), _topicRestricted(false)
{
}

Channel::Channel(const std::string &name): _name(name), _limit(0), _inviteOnly(false), _topicRestricted(false)
{
}

Channel::~Channel()
{
}

Channel::Channel(const Channel &copy)
{
	*this = copy;
}

Channel	&Channel::operator=(const Channel &other)
{
	this->_name = other._name;
	this->_topic = other._topic;
	this->_key = other._key;
	this->_limit = other._limit;
	this->_inviteOnly = other._inviteOnly;
	this->_topicRestricted = other._topicRestricted;
	this->_members = other._members;
	this->_operators = other._operators;
	this->_invited = other._invited;
	return (*this);
}

const std::string	&Channel::getName() const
{
	return (_name);
}

const std::string	&Channel::getTopic() const
{
	return (_topic);
}

void	Channel::setTopic(const std::string &topic)
{
	_topic = topic;
}

bool	Channel::isInviteOnly() const
{
	return (_inviteOnly);
}

bool	Channel::isTopicRestricted() const
{
	return (_topicRestricted);
}

const std::string	&Channel::getKey() const
{
	return (_key);
}

size_t	Channel::getLimit() const
{
	return (_limit);
}

bool	Channel::setMode(char mode, bool enable, const std::string &param)
{
	if (mode == 'i')
		_inviteOnly = enable;
	else if (mode == 't')
		_topicRestricted = enable;
	else if (mode == 'k')
	{
		if (enable)
			_key = param;
		else
			_key.clear();
	}
	else if (mode == 'l')
	{
		if (enable)
			_limit = static_cast<size_t>(std::atoi(param.c_str()));
		else
			_limit = 0;
	}
	else
		return (false);
	return (true);
}

size_t	Channel::memberCount() const
{
	return (_members.size());
}

bool	Channel::isEmpty() const
{
	return (_members.empty());
}

bool	Channel::isMember(Client *c) const
{
	return (std::find(_members.begin(), _members.end(), c) != _members.end());
}

bool	Channel::isOperator(Client *c) const
{
	return (_operators.count(c) > 0);
}

void	Channel::addOperator(Client *c)
{
	_operators.insert(c);
}

void	Channel::removeOperator(Client *c)
{
	_operators.erase(c);
}

void	Channel::invite(Client *c)
{
	_invited.insert(c);
}

void	Channel::uninvite(Client *c)
{
	_invited.erase(c);
}

bool	Channel::isInvited(Client *c) const
{
	return (_invited.count(c) > 0);
}

bool	Channel::addMember(Client *c)
{
	if (isMember(c))
		return (false);
	_members.push_back(c);
	_invited.erase(c);
	return (true);
}

Client	*Channel::removeMember(Client *c)
{
	std::vector<Client *>::iterator	it = std::find(_members.begin(), _members.end(), c);

	if (it != _members.end())
		_members.erase(it);
	_operators.erase(c);
	_invited.erase(c);
	if (_operators.empty() && !_members.empty())
	{
		_operators.insert(_members.front());
		return (_members.front());
	}
	return (NULL);
}

std::string	Channel::getModeString() const
{
	std::string ModeString;
	
	ModeString = "+";
	if (_inviteOnly)
		ModeString += 'i';
	if (_topicRestricted)
		ModeString+= 't';
	if (!_key.empty())
		ModeString+='k';
	if (_limit > 0)
		ModeString += 'l';
	if (!_key.empty())
		ModeString += " " + _key;
	if (_limit > 0)
	{
		std::ostringstream	oss;

		oss << _limit;
		ModeString += " " + oss.str();
	}
	return (ModeString);
}

std::string	Channel::getNamesList() const
{
	std::string NameList;
	for (std::vector<Client *>::const_iterator it = _members.begin(); it != _members.end(); ++it)
	{
		if (it != _members.begin())
				NameList += " ";
		if (isOperator(*it))
			NameList += "@";
		NameList += (*it)->getNick();

	}
	return (NameList);
}

const std::vector<Client *>	&Channel::getMembers()const
{
	return (this->_members);
}
