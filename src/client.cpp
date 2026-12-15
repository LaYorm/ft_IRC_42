/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pthibaud <pthibaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/27 11:30:18 by yorimek           #+#    #+#             */
/*   Updated: 2026/11/13 19:17:50 by pthibaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/Client.hpp"

Client::Client(): _socketClient(-1), _is_registered(false), _check_passwrd(false), _check_user(false), _check_nick(false), _to_close(false)
{
}
Client::~Client()
{
}


Client::Client(int clientSkt): _socketClient(clientSkt), _is_registered(false), _check_passwrd(false), _check_user(false), _check_nick(false), _to_close(false)
{
}


Client::Client(const Client &copy)
{
	*this = copy;
}

Client	&Client::operator=(const Client &other)
{
	if (this != &other)
	{
		this->_buffer = other._buffer;
		this->_username = other._username;
		this->_realname = other._realname;
		this->_nick = other._nick;
		this->_hostname = other._hostname;
		this->_outBuffer = other._outBuffer;
		this->_socketClient = other._socketClient;
		this->_is_registered = other._is_registered;
		this->_check_passwrd = other._check_passwrd;
		this->_check_user = other._check_user;
		this->_check_nick = other._check_nick;
		this->_to_close = other._to_close;
		this->_close_reason = other._close_reason;
	}
	return (*this);
}
bool	Client::getToClose()
{
	return (this->_to_close);
}

const std::string	&Client::getCloseReason()
{
	return (this->_close_reason);
}

void	Client::markToClose(const std::string &reason)
{
	if (this->_to_close == false)
	{
		this->_to_close = true;
		this->_close_reason = reason;
	}
}

std::string	Client::getNick()
{
	return (this->_nick);
}

std::string	Client::getUserName()
{
	return (this->_username);
}

std::string	Client::getRealName()
{
	return (this->_realname);
}

std::string	Client::getHostname()
{
	return (this->_hostname);
}

int	Client::getSocket()
{
	return (this->_socketClient);
}

bool	Client::getIsRegistered()
{
	return (this->_is_registered);
}

bool	Client::getCheckPass()
{
	return (this->_check_passwrd);
}

void	Client::setCheckPass(bool status)
{
	this->_check_passwrd = status;
}

void	Client::setCheckUser(bool status)
{
	this->_check_user = status;
}

void	Client::setCheckNick(bool status)
{
	this->_check_nick = status;
}

void	Client::setRegistered(bool status)
{
	this->_is_registered = status;
}

bool	Client::getCheckUser()
{
	return (this->_check_user);
}

bool	Client::getCheckNick()
{
	return (this->_check_nick);
}

std::string	&Client::getBuffer()
{
	return (this->_buffer);
}

std::string	&Client::getBufferOut()
{
	return (this->_outBuffer);
}

std::string	Client::getPrefix()
{
	std::string	prefix = this->_nick + "!" + this->_username + "@" + this->_hostname;
	return (prefix);
}

void	Client::setBuffer(char *buf, int n_bytes)
{
	this->_buffer.append(buf, n_bytes);
}

void	Client::setHostname(char *ip)
{
	this->_hostname = ip;
}

void	Client::setNick(std::string newnick)
{
	this->_nick = newnick;
	return ;
}

void	Client::setUserName(std::string username)
{
	this->_username = username;
}

void	Client::setRealName(std::string realname)
{
	this->_realname = realname;
}

void	Client::appendOut(const std::string &rep)
{
	this->_outBuffer += rep + "\r\n";
}
