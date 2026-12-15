/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   Commands.cpp									   :+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: yorimek <yorimek@student.42.fr>			+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2026/10/27 11:48:04 by yorimek		   #+#	#+#			 */
/*   Updated: 2026/11/10 16:46:35 by yorimek		  ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "../include/Commands.hpp"
#include "../include/Server.hpp"
#include "../include/Client.hpp"
#include "../include/Message.hpp"
 
static void	joinOne(Server &srv, Client &c, const std::string &name, const std::string &key)
{
	if (name.empty() || name[0] != '#' || name.size() > 50
		|| name.find_first_of("\a") != std::string::npos)
	{
		std::string msg = Replies::ERR_NOSUCHCHANNEL(srv.getName(), c.getNick(), name);
		srv.ft_add_message_out(c, msg);
		return;
	}
	Channel *ch = srv.ft_findChannel(name);
	if (ch == NULL)
	{
		ch = srv.ft_createChannel(name);
		ch->addOperator(&c);
	}
	if (ch->isMember(&c))
		return;
	if (!ch->getKey().empty() && ch->getKey() != key)
	{
		std::string msg = Replies::ERR_BADCHANNELKEY(srv.getName(), c.getNick(), ch->getName());
		srv.ft_add_message_out(c, msg);
		return;
	}
	if (ch->getLimit() > 0 && ch->memberCount() >= ch->getLimit())
	{
		std::string msg = Replies::ERR_CHANNELISFULL(srv.getName(), c.getNick(), ch->getName());
		srv.ft_add_message_out(c, msg);
		return;
	}
	if (ch->isInviteOnly() && !ch->isInvited(&c))
	{
		std::string msg = Replies::ERR_INVITEONLYCHAN(srv.getName(), c.getNick(), ch->getName());
		srv.ft_add_message_out(c, msg);
		return;
	}
	ch->addMember(&c);
	srv.ft_broadcast(*ch, ":" + c.getPrefix() + " JOIN " + ch->getName(), NULL);
	if (!ch->getTopic().empty())
	{
		std::string msg = Replies::RPL_TOPIC(srv.getName(), c.getNick(), ch->getName(), ch->getTopic());
		srv.ft_add_message_out(c, msg);
	}
	else
	{
		std::string msg = Replies::RPL_NOTOPIC(srv.getName(), c.getNick(), ch->getName());
		srv.ft_add_message_out(c, msg);
	}
	std::string msg = Replies::RPL_NAMREPLY(srv.getName(), c.getNick(), ch->getName(), ch->getNamesList());
	srv.ft_add_message_out(c, msg);
	msg = Replies::RPL_ENDOFNAMES(srv.getName(), c.getNick(), ch->getName());
	srv.ft_add_message_out(c, msg);
}

void	cmdJoin(Server &srv, Client &c, const Message &m)
{
	if (m.paramCount() < 1)
	{
		std::string msg = Replies::ERR_NEEDMOREPARAMS(srv.getName(), c.getNick(), "JOIN");
		srv.ft_add_message_out(c, msg);
		return;
	}
	std::vector<std::string>	names = ft_split_csv(m.getParam(0));
	std::vector<std::string>	keys = ft_split_csv(m.getParam(1));

	for (size_t i = 0; i < names.size(); i++)
	{
		if (i < keys.size())
			joinOne(srv, c, names[i], keys[i]);
		else
			joinOne(srv, c, names[i], "");
	}
}

static void	partOne(Server &srv, Client &c, const std::string &name, bool withReason, const std::string &reason)
{
	Channel *ch = srv.ft_findChannel(name);
	std::string owo;
	if (ch == NULL)
	{
		std::string msg = Replies::ERR_NOSUCHCHANNEL(srv.getName(), c.getNick(), name);
		srv.ft_add_message_out(c, msg);
		return;
	}
	if (!ch->isMember(&c))
	{
		std::string msg = Replies::ERR_NOTONCHANNEL(srv.getName(), c.getNick(), ch->getName());
		srv.ft_add_message_out(c, msg);
		return;
	}
	if (withReason)
		owo = " :" + reason;
	srv.ft_broadcast(*ch, ":" + c.getPrefix() + " PART " + ch->getName() + owo, NULL);
	srv.ft_remove_member(*ch, &c);
	if (ch->isEmpty())
		srv.ft_removeChannel(name);
}

void	cmdPart(Server &srv, Client &c, const Message &m)
{
	if (m.paramCount() < 1)
	{
		std::string msg = Replies::ERR_NEEDMOREPARAMS(srv.getName(), c.getNick(), "PART");
		srv.ft_add_message_out(c, msg);
		return;
	}
	std::vector<std::string>	names = ft_split_csv(m.getParam(0));

	for (size_t i = 0; i < names.size(); i++)
		partOne(srv, c, names[i], m.paramCount() > 1, m.getParam(1));
}

void	cmdTopic(Server &srv, Client &c, const Message &m)
{
	if (m.paramCount() < 1)
	{
		std::string msg = Replies::ERR_NEEDMOREPARAMS(srv.getName(), c.getNick(), "TOPIC");
		srv.ft_add_message_out(c, msg);
		return;
	}
	Channel *ch = srv.ft_findChannel(m.getParam(0));
	if (ch == NULL)
	{
		std::string msg = Replies::ERR_NOSUCHCHANNEL(srv.getName(), c.getNick(), m.getParam(0));
		srv.ft_add_message_out(c, msg);
		return;
	}
	if (!ch-> isMember(&c))
	{
		std::string msg = Replies::ERR_NOTONCHANNEL(srv.getName(), c.getNick(), ch->getName());
		srv.ft_add_message_out(c, msg);
		return;
	}
	if (m.paramCount() == 1 && ch -> getTopic().empty())
	{
		std::string msg = Replies::RPL_NOTOPIC(srv.getName(), c.getNick(), ch->getName());
		srv.ft_add_message_out(c, msg);
		return;
	}
	if (m.paramCount() == 1)
	{
		std::string msg = Replies::RPL_TOPIC(srv.getName(), c.getNick(), ch->getName(), ch->getTopic());
		srv.ft_add_message_out(c, msg);
		return;
	}
	if (m.paramCount() > 1 && ch->isTopicRestricted() && !ch->isOperator(&c))
	{
		std::string msg = Replies::ERR_CHANOPRIVSNEEDED(srv.getName(), c.getNick(), ch->getName());
		srv.ft_add_message_out(c, msg);
		return;
	}
	ch->setTopic(m.getParam(1));
	srv.ft_broadcast(*ch, ":" + c.getPrefix()+" TOPIC "+ ch->getName() + " :" + ch->getTopic(), NULL);
}

static void	kickOne(Server &srv, Client &c, const std::string &chName, const std::string &nick, const Message &m)
{
	Channel *ch = srv.ft_findChannel(chName);
	if (ch == NULL)
	{
		std::string msg = Replies::ERR_NOSUCHCHANNEL(srv.getName(), c.getNick(), chName);
		srv.ft_add_message_out(c, msg);
		return;
	}
	if (!ch->isMember(&c))
	{
		std::string msg = Replies::ERR_NOTONCHANNEL(srv.getName(), c.getNick(), ch->getName());
		srv.ft_add_message_out(c, msg);
		return;
	}
	if (!ch->isOperator(&c))
	{
		std::string msg = Replies::ERR_CHANOPRIVSNEEDED(srv.getName(), c.getNick(), ch->getName());
		srv.ft_add_message_out(c, msg);
		return;
	}
	Client *target = srv.ft_findByNick(nick);
	if (target == NULL)
	{
		std::string msg = Replies::ERR_NOSUCHNICK(srv.getName(), c.getNick(), nick);
		srv.ft_add_message_out(c, msg);
		return;
	}
	if (!ch->isMember(target))
	{
		std::string msg = Replies::ERR_USERNOTINCHANNEL(srv.getName(), c.getNick(), nick, ch->getName());
		srv.ft_add_message_out(c, msg);
		return;
	}
	std::string msg = ":" + c.getPrefix() + " KICK " + ch->getName() + " " + target->getNick();
	if (m.paramCount() > 2)
		msg += " :" + m.getParam(2);
	srv.ft_broadcast(*ch, msg, NULL);
	srv.ft_remove_member(*ch, target);
	if (ch->isEmpty())
		srv.ft_removeChannel(chName);
}

void	cmdKick(Server &srv, Client &c, const Message &m)
{
	if (m.paramCount() < 2)
	{
		std::string msg = Replies::ERR_NEEDMOREPARAMS(srv.getName(), c.getNick(), "KICK");
		srv.ft_add_message_out(c, msg);
		return;
	}
	std::vector<std::string>	chans = ft_split_csv(m.getParam(0));
	std::vector<std::string>	nicks = ft_split_csv(m.getParam(1));

	if (chans.size() == 1)
	{
		for (size_t i = 0; i < nicks.size(); i++)
			kickOne(srv, c, chans[0], nicks[i], m);
	}
	else if (chans.size() == nicks.size())
	{
		for (size_t i = 0; i < chans.size(); i++)
			kickOne(srv, c, chans[i], nicks[i], m);
	}
	else
	{
		std::string msg = Replies::ERR_NEEDMOREPARAMS(srv.getName(), c.getNick(), "KICK");
		srv.ft_add_message_out(c, msg);
	}
}

void	cmdInvite(Server &srv, Client &c, const Message &m)
{
	if (m.paramCount() < 2)
	{
		std::string msg = Replies::ERR_NEEDMOREPARAMS(srv.getName(), c.getNick(), "INVITE");
		srv.ft_add_message_out(c, msg);
		return;
	}
	Channel *ch = srv.ft_findChannel(m.getParam(1));
	if (ch == NULL)
	{
		std::string msg = Replies::ERR_NOSUCHCHANNEL(srv.getName(), c.getNick(), m.getParam(1));
		srv.ft_add_message_out(c, msg);
		return;
	}
	if (!ch-> isMember(&c))
	{
		std::string msg = Replies::ERR_NOTONCHANNEL(srv.getName(), c.getNick(), ch->getName());
		srv.ft_add_message_out(c, msg);
		return;
	}
	Client *target = srv.ft_findByNick(m.getParam(0));
	if (target == NULL)
	{
		std::string msg = Replies::ERR_NOSUCHNICK(srv.getName(), c.getNick(), m.getParam(0));
		srv.ft_add_message_out(c, msg);
		return;
	}
	if (!ch ->isOperator(&c))
	{
		std::string msg = Replies::ERR_CHANOPRIVSNEEDED(srv.getName(), c.getNick(), ch->getName());
		srv.ft_add_message_out(c, msg);
		return;
	}
	if (ch -> isMember(target))
	{
		std::string msg = Replies::ERR_USERONCHANNEL(srv.getName(), c.getNick(),m.getParam(0), ch->getName());
		srv.ft_add_message_out(c, msg);
		return;
	}
	ch->invite(target);
	std::string msg = Replies::RPL_INVITING(srv.getName(), c.getNick(), target->getNick(), ch->getName());
	srv.ft_add_message_out(c, msg);
	msg = (":" + c.getPrefix()+" INVITE "+ target->getNick() + " " + ch->getName());
	srv.ft_add_message_out(*target, msg);
}

static void	addAppliedMode(std::string &applied, char &lastSign, bool status, char letter)
{
	char	sign = '-';
	if (status == true)
		sign = '+';
	if (sign != lastSign)
	{
		applied += sign;
		lastSign = sign;
	}
	applied += letter;
}

void	cmdMode(Server &srv, Client &c, const Message &m)
{
	if (m.paramCount() < 1)
	{
		std::string msg = Replies::ERR_NEEDMOREPARAMS(srv.getName(), c.getNick(), "MODE");
		srv.ft_add_message_out(c, msg);
		return;
	}
	if (m.getParam(0)[0] != '#')
	{
		if (ft_to_lower(m.getParam(0)) != ft_to_lower(c.getNick()))
		{
			std::string msg = Replies::ERR_USERSDONTMATCH(srv.getName(), c.getNick());
			srv.ft_add_message_out(c, msg);
		}
		else if (m.paramCount() == 1)
		{
			std::string msg = Replies::RPL_UMODEIS(srv.getName(), c.getNick(), "+");
			srv.ft_add_message_out(c, msg);
		}
		return;
	}
	Channel *ch = srv.ft_findChannel(m.getParam(0));
	if (ch == NULL)
	{
		std::string msg = Replies::ERR_NOSUCHCHANNEL(srv.getName(), c.getNick(), m.getParam(0));
		srv.ft_add_message_out(c, msg);
		return;
	}
	if (!ch->isMember(&c))
	{
		std::string msg = Replies::ERR_NOTONCHANNEL(srv.getName(), c.getNick(), ch->getName());
		srv.ft_add_message_out(c, msg);
		return;
	}
	if (m.paramCount() == 1)
	{
		std::string msg = Replies::RPL_CHANNELMODEIS(srv.getName(), c.getNick(), ch->getName(), ch->getModeString());
		srv.ft_add_message_out(c, msg);
		return;
	}
	if (m.paramCount() == 2 && m.getParam(1) == "b")
		return ;
	if (!ch ->isOperator(&c))
	{
		std::string msg = Replies::ERR_CHANOPRIVSNEEDED(srv.getName(), c.getNick(), ch->getName());
		srv.ft_add_message_out(c, msg);
		return;
	}
	std::string mode= m.getParam(1);
	std::string applied;
	std::string params;
	char lastSign = 0;
	size_t arg = 2;
	bool status = true;
	for(size_t i = 0; i < mode.size(); i++)
	{
		if (mode[i] == '+')
			status = true;
		else if (mode[i] == '-')
			status = false;
		else if (mode[i] == 'i')
		{
			ch->setMode('i', status);
			addAppliedMode(applied, lastSign, status, 'i');
		}
		else if (mode [i] == 't')
		{
			ch->setMode ('t', status);
			addAppliedMode(applied, lastSign, status, 't');
		}
		else if (mode[i] == 'k')
		{
			if (status == true)
			{
				if (arg < m.paramCount())
				{
					if (!m.getParam(arg).empty())
					{
						ch->setMode('k', status, m.getParam(arg));
						addAppliedMode(applied, lastSign, status, 'k');
						params += " " + m.getParam(arg);
					}
					arg++;
				}
			}
			else
			{
				ch->setMode('k', status);
				addAppliedMode(applied, lastSign, status, 'k');
			}
		}
		else if (mode[i] == 'l')
		{
			if (status == true)
			{
				if (arg < m.paramCount())
				{
					if (std::atoi(m.getParam(arg).c_str()) > 0)
					{
						ch->setMode('l', status, m.getParam(arg));
						addAppliedMode(applied, lastSign, status, 'l');
						params += " " + m.getParam(arg);
					}
					arg++;
				}
			}
			else
			{
				ch->setMode('l', status);
				addAppliedMode(applied, lastSign, status, 'l');
			}
		}
		else if (mode[i] == 'o')
		{
			if (arg < m.paramCount())
			{
				std::string nick = m.getParam(arg);
				arg++;
				Client *target = srv.ft_findByNick(nick);
				if (target == NULL)
				{
					std::string msg = Replies::ERR_NOSUCHNICK(srv.getName(), c.getNick(), nick);
					srv.ft_add_message_out(c, msg);
				}
				else if (!ch->isMember(target))
				{
					std::string msg = Replies::ERR_USERNOTINCHANNEL(srv.getName(), c.getNick(), nick, ch->getName());
					srv.ft_add_message_out(c, msg);
				}
				else if (status == true)
				{
						ch->addOperator(target);
						addAppliedMode(applied, lastSign, status, 'o');
						params += " " + target->getNick();
				}
				else
				{
						ch->removeOperator(target);
						addAppliedMode(applied, lastSign, status, 'o');
						params += " " + target->getNick();
				}
			}
		}
		else
		{
			std::string msg = Replies::ERR_UNKNOWNMODE(srv.getName(), c.getNick(), mode[i]);
			srv.ft_add_message_out(c, msg);
		}
	}
	if (!applied.empty())
		srv.ft_broadcast(*ch, ":" + c.getPrefix() + " MODE " + ch->getName() + " " + applied + params, NULL);
}

void	cmdPrivMsg(Server &srv, Client &clt, const Message &msg)
{
	if (msg.paramCount() < 1)
	{
		std::string	ret_msg = Replies::ERR_NORECIPIENT(srv.getName(), clt.getNick(), msg.getCommand());
		srv.ft_add_message_out(clt, ret_msg);
		return ;
	}
	if (msg.paramCount() < 2 || msg.getParam(1).empty())
	{
		std::string	ret_msg = Replies::ERR_NOTEXTTOSEND(srv.getName(), clt.getNick());
		srv.ft_add_message_out(clt, ret_msg);
		return ;
	}
	std::string list_targets = msg.getParam(0);
	std::string	msg_to_send = msg.getParam(1);
	std::string	target;
	for (size_t i = 0; i != std::string::npos;)
	{
		size_t	virg = list_targets.find(",", i);	
		if (virg == std::string::npos)
		{
			target = list_targets.substr(i);
			i = virg;
		}
		else
		{
			target = list_targets.substr(i, virg - i);
			i = virg + 1;
		}
		srv.ft_send_privmsg(clt, msg_to_send, target);
	}
}

void	cmdPass(Server &srv, Client &clt, const Message &msg)
{
	if (clt.getCheckPass() == true)
	{
		std::string ret_msg = Replies::ERR_ALREADYREGISTRED(srv.getName(), clt.getNick());
		srv.ft_add_message_out(clt, ret_msg);
		return ;
	}
	if (msg.paramCount() < 1)
	{
		std::string ret_msg = Replies::ERR_NEEDMOREPARAMS(srv.getName(), clt.getNick(), msg.getCommand());
		srv.ft_add_message_out(clt, ret_msg);
		return ;
	}
	std::string clt_pass = msg.getParam(0);
	if (clt_pass != srv.getPassWord())
	{
		std::string ret_msg = Replies::ERR_PASSWDMISMATCH(srv.getName(), clt.getNick());
		srv.ft_add_message_out(clt, ret_msg);
		return ;
	}
	clt.setCheckPass(true);
	srv.ft_check_client_registered(clt);
}

void	cmdNick(Server &srv, Client &clt, const Message &msg)
{
	if (msg.paramCount() < 1)
	{
		std::string ret_msg = Replies::ERR_NONICKNAMEGIVEN(srv.getName(), clt.getNick());
		srv.ft_add_message_out(clt, ret_msg);
		return ;
	}
	std::string	nick = msg.getParam(0);
	if (ft_is_valid_nick(nick) == false)
	{
		std::string ret_msg = Replies::ERR_ERRONEUSNICKNAME(srv.getName(), clt.getNick(), nick);
		srv.ft_add_message_out(clt, ret_msg);
		return ;
	}
	Client *SearchNick = srv.ft_findByNick(nick);
	if (SearchNick != NULL && SearchNick != &clt)
	{
		std::string ret_msg = Replies::ERR_NICKNAMEINUSE(srv.getName(), clt.getNick(), nick);
		srv.ft_add_message_out(clt, ret_msg);
		return ;
	}
	std::string old_nick = clt.getNick();
	clt.setNick(nick);
	if (clt.getIsRegistered() == true && old_nick != nick)
	{
		std::string	notif_all = ":" + old_nick + "!" + clt.getUserName() + "@" + clt.getHostname() + " NICK :" + nick;
		srv.ft_display_client_channel(clt, notif_all);
	}
	clt.setCheckNick(true);
	srv.ft_check_client_registered(clt);
}

void	cmdUser(Server &srv, Client &clt, const Message &msg)
{
	if (msg.paramCount() < 4)
	{
		std::string ret_msg = Replies::ERR_NEEDMOREPARAMS(srv.getName(), clt.getNick(), msg.getCommand());
		srv.ft_add_message_out(clt, ret_msg);
		return ;
	}
	if (clt.getCheckUser() == true)
	{
		std::string ret_msg = Replies::ERR_ALREADYREGISTRED(srv.getName(), clt.getNick());
		srv.ft_add_message_out(clt, ret_msg);
		return ;
	}
	clt.setUserName(msg.getParam(0));
	clt.setRealName(msg.getParam(3));
	clt.setCheckUser(true);
	srv.ft_check_client_registered(clt);
}

void	cmdQuit(Server &srv, Client &clt, const Message &msg)
{
	std::string	exit_msg = clt.getNick(); 

	if (msg.paramCount() > 0)
		exit_msg = msg.getParam(0);
	srv.ft_disconnect_client(clt, exit_msg);
}
void	cmdPing(Server &srv, Client &clt, const Message &msg)
{
	if (msg.paramCount() < 1)
	{
		std::string	ret_msg = Replies::ERR_NEEDMOREPARAMS(srv.getName(), clt.getNick(), msg.getCommand());
		srv.ft_add_message_out(clt, ret_msg);
		return ;
	}
	srv.ft_add_message_out(clt, ":" + srv.getName() + " PONG " + srv.getName() + " :" + msg.getParam(0));
}

void	cmdWho(Server &srv, Client &clt, const Message &msg)
{
	std::string	mask = msg.getParam(0);
	Channel		*ch = srv.ft_findChannel(mask);

	if (ch != NULL)
	{
		const std::vector<Client *>	&members = ch->getMembers();

		for (size_t i = 0; i < members.size(); i++)
		{
			std::string	flags = "H";

			if (ch->isOperator(members[i]))
				flags += "@";
			srv.ft_add_message_out(clt, Replies::RPL_WHOREPLY(srv.getName(), clt.getNick(), ch->getName(),
				members[i]->getUserName(), members[i]->getHostname(), members[i]->getNick(),
				flags, members[i]->getRealName()));
		}
	}
	else
	{
		Client	*target = srv.ft_findByNick(mask);

		if (target != NULL)
			srv.ft_add_message_out(clt, Replies::RPL_WHOREPLY(srv.getName(), clt.getNick(), "*",
				target->getUserName(), target->getHostname(), target->getNick(),
				"H", target->getRealName()));
	}
	srv.ft_add_message_out(clt, Replies::RPL_ENDOFWHO(srv.getName(), clt.getNick(), mask));
}
