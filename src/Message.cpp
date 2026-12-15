/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Message.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yorimek <yorimek@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/27 11:46:21 by yorimek           #+#    #+#             */
/*   Updated: 2026/11/13 11:33:40 by yorimek          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/Message.hpp"
 
Message::Message(const std::string &line)
{
	parse(line);
}
Message::~Message()
{
}
Message::Message(const Message &other)
	: _prefix(other._prefix), _command(other._command), _params(other._params)
{
}
Message	&Message::operator=(const Message &other)
{
	if (this != &other)
	{
		_prefix = other._prefix;
		_command = other._command;
		_params = other._params;
	}
	return (*this);
}
const std::string	&Message::getPrefix() const 
{
    return (_prefix); 
}
const std::string	&Message::getCommand() const 
{
    return (_command);
}
const std::vector<std::string>	&Message::getParams() const 
{
    return (_params); 
}
size_t	Message::paramCount() const 
{ 
    return (_params.size());
}
bool	Message::isEmpty() const 
{
    return (_command.empty());
}
const std::string	&Message::getParam(size_t i) const
{
	static const std::string	empty;
 
	if (i >= _params.size())
		return (empty);
	return (_params[i]);
}
 
void	Message::parse(const std::string &line)
{
	std::string	buff;
	std::string	param;

	buff = line;
	buff.erase(buff.find_last_not_of("\r\n") + 1);
	for (size_t i = 0; i < buff.size(); i++)
	{
		if (buff[i] == ' ')
			continue ;
		if (_command.empty() && buff[i] == ':')
		{
			i++;
			while (i < buff.size() && buff[i] != ' ')
			{
				_prefix += buff[i];
				i++;
			}
			continue ;
		}
		if (_command.empty())
		{
			while (i < buff.size() && buff[i] != ' ')
			{
				_command += static_cast<char>(std::toupper(static_cast<unsigned char>(buff[i])));
				i++;
			}
			continue ;
		}
		if (buff[i] == ':')
		{
			_params.push_back(buff.substr(i + 1));
			break ;
		}
		param.clear();
		while (i < buff.size() && buff[i] != ' ')
		{
			param += buff[i];
			i++;
		}
		_params.push_back(param);
	}
}
 
