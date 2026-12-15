#ifndef CHANNEL_HPP
# define CHANNEL_HPP

# include <string>
# include <vector>
# include <set>

class Client;

class Channel
{
private:

	std::string				_name;
	std::string				_topic;
	std::string				_key;
	size_t					_limit;
	bool					_inviteOnly;
	bool					_topicRestricted;
	std::vector<Client *>	_members;
	std::set<Client *>		_operators;
	std::set<Client *>		_invited;
public:
	Channel();
	~Channel();
	Channel(const std::string &name);
	Channel(const Channel &copy);
	Channel	&operator=(const Channel &other);

	const std::string			&getName() const;
	const std::string			&getTopic() const;
	const std::string			&getKey() const;
	const std::vector<Client *>	&getMembers()const;
	std::string					getModeString() const;
	std::string					getNamesList() const;
	size_t						getLimit() const;
	size_t						memberCount() const;
	void						setTopic(const std::string &topic);
	Client						*removeMember(Client *c);
	void						addOperator(Client *c);
	void						removeOperator(Client *c);
	void						invite(Client *c);
	void						uninvite(Client *c);
	bool						setMode(char mode, bool enable, const std::string &param = "");
	bool						addMember(Client *c);
	bool						isMember(Client *c) const;
	bool						isEmpty() const;
	bool						isOperator(Client *c) const;
	bool						isInvited(Client *c) const;
	bool						isInviteOnly() const;
	bool						isTopicRestricted() const;

};

#endif
