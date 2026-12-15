#ifndef MESSAGE_HPP
# define MESSAGE_HPP
 
#include <string>
#include <vector>
#include <cctype>


class Message
{
private:
	void	parse(const std::string &line);
 
	std::string					_prefix;
	std::string					_command;
	std::vector<std::string>	_params;
public:
	Message(const std::string &line);
	~Message();
	Message(const Message &other);
	Message	&operator=(const Message &other);
 
	const std::string					&getPrefix() const;
	const std::string					&getCommand() const;
	const std::vector<std::string>		&getParams() const;
	size_t								paramCount() const;
	const std::string					&getParam(size_t i) const;
	bool								isEmpty() const;
};
 
#endif
 
