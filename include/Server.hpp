/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pthibaud <pthibaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 12:38:38 by yorimek           #+#    #+#             */
/*   Updated: 2026/11/13 19:08:00 by pthibaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
# define SERVER_HPP

#include <iostream>
#include <cstdlib>
#include <cstring>
#include <netinet/in.h>
#include <vector>
#include <map>
#include <poll.h>
#include <csignal>
#include <cerrno>
#include <fcntl.h>
#include <unistd.h>
#include <arpa/inet.h>
#include "Client.hpp"
#include "Message.hpp"
#include "Commands.hpp"
#include "Replies.hpp"
#include "Channel.hpp"

extern volatile sig_atomic_t	g_stop;

typedef	void (*CommandFunction)(Server &s, Client &clt, const Message &msg);

class Server 
{
	private:
		int										_port;
		int										_socketServ;
		std::string								_passwrd;
		std::string								_name;
		std::vector<pollfd>						_pollfds;
		std::map<int, Client>					_MapClient;
		std::map<std::string, CommandFunction>	_MapCmd;
		std::map<std::string, Channel>			_MapChannel;

		Server(const Server &copy);
		Server	&operator=(const Server &other);

	public:
		Server(char **argv);
		~Server();
		
		std::vector<pollfd>				&getPollFds();
		std::map<int, Client>			&getAllMapClient();
		std::map<std::string, Channel>	&getAllMapChannel();
		std::string 					getName()const;
		std::string						getPassWord()const;
		int								getSocket()const;
		int								getPort()const;
		void							setSocket();
		void							setMapClient(int socketClt, Client clt);
		void							setMapCmd();
		void							ft_receiv(int i_poll);
		void							ft_send(int i_poll);
		void							ft_analyse_buffer(Client &clt);
		void							ft_call_cmd(Client &clt, Message &msg);
		void							ft_call_registration_cmd(Client &clt, Message &msg);
		Client							&getMapClient(int socketClt);
		Client							*ft_findByNick(const std::string nick);
		Channel							*ft_createChannel(const std::string param);
		Channel							*ft_findChannel(const std::string param);
		void							ft_removeChannel(const std::string param);
		void							ft_add_message_out(Client &clt, const std::string &message);
		void							ft_broadcast(Channel &ch, const std::string &msg, Client *except);
		void							ft_display_client_channel(Client &clt, std::string &message);
		void							ft_check_client_registered(Client &clt);
		void							ft_send_privmsg(Client &clt, const std::string &msg_to_send, const std::string &target);
		void							ft_disconnect_client(Client &clt, const std::string exit_msg);
		void							ft_purge_closed();
		void							ft_remove_member(Channel &ch, Client *c);
};

class ServerException: public std::exception
{
	private:
		std::string	_message;
	public:
		ServerException(const std::string msg): _message(msg){}
		virtual ~ServerException() throw(){}
		virtual const char *what() const throw()
		{
			return (_message.c_str());
		}
};

#endif