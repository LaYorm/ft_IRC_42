/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_net.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pthibaud <pthibaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/28 11:51:35 by yorimek           #+#    #+#             */
/*   Updated: 2026/11/13 19:18:23 by pthibaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/Server.hpp"

static void	ft_handle_cap(Server &srv, Client &clt, const Message &msg)
{
	std::string	nick = clt.getNick();

	if (nick.empty())
		nick = "*";
	if (msg.getParam(0) == "LS" || msg.getParam(0) == "LIST")
		srv.ft_add_message_out(clt, ":" + srv.getName() + " CAP " + nick + " " + msg.getParam(0) + " :");
	else if (msg.getParam(0) == "REQ")
		srv.ft_add_message_out(clt, ":" + srv.getName() + " CAP " + nick + " NAK :" + msg.getParam(1));
}

void	Server::ft_call_cmd(Client &clt, Message &msg)
{
	std::map<std::string, CommandFunction>::iterator	it;
	std::string											command;

	command = msg.getCommand();
	if (command == "CAP")
	{
		ft_handle_cap(*this, clt, msg);
		return ;
	}
	it = this->_MapCmd.find(command);
	if (it != this->_MapCmd.end())
		it->second(*this, clt, msg);
	else
	{
		if (command == "PASS" || command == "USER")
		{
			std::string ret_msg = Replies::ERR_ALREADYREGISTRED(this->getName(), clt.getNick());
			this->ft_add_message_out(clt, ret_msg);			
		}
		else
		{
			std::string ret_msg = Replies::ERR_UNKNOWNCOMMAND(this->getName(), clt.getNick(), msg.getCommand());
			this->ft_add_message_out(clt, ret_msg);
		}
	}
}
void	Server::ft_call_registration_cmd(Client &clt, Message &msg)
{
	std::string	command;

	command = msg.getCommand();
	if (command == "CAP")
	{
		ft_handle_cap(*this, clt, msg);
		return ;
	}
	if (command == "PING")
	{
		cmdPing(*this, clt, msg);
		return ;
	}
	if (command == "QUIT")
	{
		cmdQuit(*this, clt, msg);
		return ;
	}
	if (command != "PASS" && !clt.getCheckPass())
	{
		std::string	ret_msg = Replies::ERR_PASSWDMISMATCH(this->_name, clt.getNick());
		this->ft_add_message_out(clt, ret_msg);
		return ;
	}
	if (command == "PASS")
		cmdPass(*this, clt, msg);
	else if (command == "USER")
		cmdUser(*this, clt, msg);
	else if (command == "NICK")
		cmdNick(*this, clt, msg);
	else
	{
		std::string ret_msg = Replies::ERR_NOTREGISTERED(this->_name, clt.getNick());
		this->ft_add_message_out(clt, ret_msg);
	}
}

void	Server::ft_analyse_buffer(Client &clt)
{
	static const size_t	max_line = 512;
	std::string			temp;
	size_t				pos;

	while (!clt.getToClose()
		&& (pos = clt.getBuffer().find('\n')) != std::string::npos)
	{
		temp = clt.getBuffer().substr(0, pos);
		clt.getBuffer().erase(0, pos + 1);
		Message msg(temp);
		if (msg.isEmpty())
			continue ;
		if (clt.getIsRegistered() == false)
			this->ft_call_registration_cmd(clt, msg);
		else
			this->ft_call_cmd(clt, msg);
	}
	if (!clt.getToClose() && clt.getBuffer().size() > max_line)
		this->ft_disconnect_client(clt, "Input line too long");
}

void	Server::ft_receiv(int i_poll)
{
	int								socket;
	std::map<int, Client>::iterator	it;
	char							buf[1024];
	int								n_bytes = 0;

	socket = this->_pollfds[i_poll].fd;
	it = this->_MapClient.find(socket);
	if (it != this->_MapClient.end())
	{
		Client	&clt = it->second;
		if ((n_bytes = recv(socket, buf, sizeof(buf), 0)) <= 0)
		{
			this->ft_disconnect_client(clt, "Client exited");
			return ;
		}
		clt.setBuffer(buf, n_bytes);
		this->ft_analyse_buffer(clt);
	}
}

void	Server::ft_send(int i_poll)
{
	int								socket;
	std::map<int, Client>::iterator	it;
	int								n_bytes;

	socket = this->_pollfds[i_poll].fd;
	it = this->_MapClient.find(socket);
	if (it != this->_MapClient.end())
	{
		Client	&clt = it->second;
		n_bytes = send(socket, clt.getBufferOut().c_str(), clt.getBufferOut().size(), MSG_NOSIGNAL);
		if (n_bytes == -1)
		{
			this->ft_disconnect_client(clt, "Error: send failed");
			return ;
		}
		clt.getBufferOut().erase(0, n_bytes);
		if (clt.getBufferOut().empty())
			this->_pollfds[i_poll].events = POLLIN;
	}	
}

void	Server::ft_add_message_out(Client &clt, const std::string &message)
{
	if (clt.getToClose())
		return ;
	clt.appendOut(message);
	for (size_t i = 0; i < this->_pollfds.size(); i++)
	{
		if (this->_pollfds[i].fd == clt.getSocket())
		{
			this->_pollfds[i].events |= POLLOUT;
			break;
		}
	}
}

void	Server::ft_broadcast(Channel &ch, const std::string &msg, Client *except)
{
	const std::vector<Client *>	&members = ch.getMembers();
	for (size_t i = 0; i < members.size(); i++)
	{
		if (members[i] == except)
			continue;
		std::string message = msg;
		this->ft_add_message_out(*members[i], message);
	}
}