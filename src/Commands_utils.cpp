/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Commands_utils.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pthibaud <pthibaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 11:41:06 by yorimek           #+#    #+#             */
/*   Updated: 2026/11/13 19:16:24 by pthibaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/Commands.hpp"
#include "../include/Server.hpp"
#include <cctype>
#include <set>

std::string ft_to_lower(const std::string or_nick)
{
	std::string nickname = or_nick;
	for (size_t i = 0; i < nickname.size(); i++)
		nickname[i] = static_cast<char>(tolower(static_cast<unsigned char>(nickname[i])));
	return (nickname);
}

bool ft_is_valid_nick(std::string nick)
{
	if (nick.empty() || nick.size() > 9)
		return (false);
	std::string	SpecialsCar = "_`|^{}[]\\";
	unsigned char	first = static_cast<unsigned char>(nick[0]);
	if (!isalpha(first) && SpecialsCar.find(nick[0]) == std::string::npos)
		return (false);
	for (size_t i = 1; i < nick.size(); i++)
	{
		unsigned char	c = static_cast<unsigned char>(nick[i]);
		if (!isalnum(c) && c != '-' && SpecialsCar.find(nick[i]) == std::string::npos)
			return (false);
	}
	return (true);
}

std::vector<std::string>	ft_split_csv(const std::string &str)
{
	std::vector<std::string>	out;
	size_t						start = 0;
	size_t						pos;

	while ((pos = str.find(',', start)) != std::string::npos)
	{
		out.push_back(str.substr(start, pos - start));
		start = pos + 1;
	}
	out.push_back(str.substr(start));
	return (out);
}

void	Server::ft_remove_member(Channel &ch, Client *c)
{
	Client	*promoted = ch.removeMember(c);

	if (promoted != NULL)
		this->ft_broadcast(ch, ":" + this->getName() + " MODE " + ch.getName() + " +o " + promoted->getNick(), NULL);
}

void	Server::ft_display_client_channel(Client &clt, std::string &message)
{
	std::set<Client *>							unique_member;
	std::map<std::string, Channel>::iterator	it_map;
	std::set<Client *>::iterator				it_set;
	
	for (it_map = this->_MapChannel.begin(); it_map != this->_MapChannel.end(); it_map++)
	{
		Channel	&ch = it_map->second;

		if (ch.isMember(&clt))
		{
			const std::vector<Client *>	&members = ch.getMembers();
			for (size_t i = 0; i < members.size(); i++)
				unique_member.insert(members[i]);
		}
	}
	unique_member.insert(&clt);
	for (it_set = unique_member.begin(); it_set != unique_member.end(); it_set++)
		this->ft_add_message_out(**it_set, message);
}

void	Server::ft_check_client_registered(Client &clt)
{
	if (!clt.getIsRegistered() && clt.getCheckPass() && clt.getCheckUser() && clt.getCheckNick())
	{
		clt.setRegistered(true);
		std::string	ret_msg = Replies::RPL_WELCOME(this->getName(), clt.getNick(), clt.getPrefix());
		this->ft_add_message_out(clt, ret_msg);
	}
}

static void	ft_send_to_channel(Server &srv, Client &clt, const std::string &message_to_send, const std::string &target)
{
	Channel	*ch_target = srv.ft_findChannel(target);

	if (ch_target != NULL)
	{
		if (ch_target->isMember(&clt))
		{
			std::vector<Client *>::const_iterator it = ch_target->getMembers().begin();
			std::string full_msg;
			for (; it < ch_target->getMembers().end(); it++)
			{
				if (*it != &clt)
				{
					full_msg = ":" + clt.getPrefix() + " PRIVMSG " + ch_target->getName() + " :" + message_to_send ;
					srv.ft_add_message_out(**it, full_msg);
				}
			}
		}
		else
		{
			std::string	ret_msg = Replies::ERR_CANNOTSENDTOCHAN(srv.getName(), clt.getNick(), ch_target->getName());
			srv.ft_add_message_out(clt, ret_msg);
			return ; 
		}
	}
	else
	{
		std::string	ret_msg = Replies::ERR_NOSUCHCHANNEL(srv.getName(), clt.getNick(), target);
		srv.ft_add_message_out(clt, ret_msg);
		return ; 
	}
}

static void	ft_send_to_client(Server &srv, Client &clt, const std::string &message_to_send, const std::string &target)
{
	Client		*clt_target = srv.ft_findByNick(target);
	std::string	full_msg;
	if (clt_target != NULL)
	{
		full_msg = ":" + clt.getPrefix() + " PRIVMSG " + target + " :" + message_to_send ;
		srv.ft_add_message_out(*clt_target, full_msg);
	}
	else
	{
		std::string	ret_msg = Replies::ERR_NOSUCHNICK(srv.getName(), clt.getNick(), target);
		srv.ft_add_message_out(clt, ret_msg);
		return ; 
	}
}

void	Server::ft_send_privmsg(Client &clt, const std::string &msg_to_send, const std::string &target)
{
	if (target.empty())
		return ;
	if (target[0] == '#')
		ft_send_to_channel(*this, clt, msg_to_send, target);
	else
		ft_send_to_client(*this, clt, msg_to_send, target);
}


void	Server::ft_disconnect_client(Client &clt, const std::string exit_msg)
{
	clt.markToClose(exit_msg);
}
void	Server::ft_purge_closed()
{
	std::vector<int>				fds;
	std::map<int, Client>::iterator	it;

	for (it = _MapClient.begin(); it != _MapClient.end(); ++it)
	{
		if (it->second.getToClose())
			fds.push_back(it->first);
	}
	for (size_t i = 0; i < fds.size(); i++)
	{
		std::map<int, Client>::iterator	clt_it = _MapClient.find(fds[i]);

		if (clt_it == _MapClient.end())
			continue ;
		ft_remove_clt_from_all_channel(*this, clt_it->second, clt_it->second.getCloseReason());
		ft_remove_fdclt_from_pollfd(*this, fds[i]);
		close(fds[i]);
		_MapClient.erase(clt_it);
	}
}
void	ft_remove_clt_from_all_channel(Server &srv, Client &clt, const std::string exit_msg)
{
	std::map<std::string, Channel>				&channels = srv.getAllMapChannel();
	std::map<std::string, Channel>::iterator	map_ch_it = channels.begin();
	std::set<Client *>							notified;
	const std::string							full_msg = ":" + clt.getPrefix() + " QUIT :" + exit_msg;

	while (map_ch_it != channels.end())
	{
		Channel	&ch = map_ch_it->second;

		if (!ch.isMember(&clt))
		{
			ch.uninvite(&clt);
			map_ch_it++;
			continue ;
		}
		const std::vector<Client *>	&members = ch.getMembers();
		for (size_t i = 0; i < members.size(); i++)
		{
			if (members[i] != &clt && notified.insert(members[i]).second)
				srv.ft_add_message_out(*members[i], full_msg);
		}
		srv.ft_remove_member(ch, &clt);
		std::map<std::string, Channel>::iterator	to_delete = map_ch_it;
		map_ch_it++;
		if (to_delete->second.isEmpty())
			channels.erase(to_delete);
	}
}

void	ft_remove_fdclt_from_pollfd(Server &srv, int socket_clt)
{
	std::vector<pollfd>::iterator	poll_it = srv.getPollFds().begin();

	for (; poll_it != srv.getPollFds().end(); poll_it++)
	{
		if (poll_it->fd == socket_clt)
		{
			srv.getPollFds().erase(poll_it);
			break;
		}
	}
}
