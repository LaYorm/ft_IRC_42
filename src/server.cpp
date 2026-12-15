/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pthibaud <pthibaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 15:40:43 by yorimek           #+#    #+#             */
/*   Updated: 2026/11/13 19:11:33 by pthibaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/Server.hpp"

volatile sig_atomic_t	g_stop = 0;

static void ft_signal_handler(int sig)
{
	(void)sig;
	g_stop = 1;
}

static bool ft_settings_client(Client &clt, sockaddr_in s_addr)
{
	char *ip;

	if (fcntl(clt.getSocket(), F_SETFL, O_NONBLOCK) < 0)
	{
		std::cerr << "Error: fcntl F_SETFL failed\n";
		return (false);
	}
	ip = inet_ntoa(s_addr.sin_addr);
	clt.setHostname(ip);
	return (true);
}

static void ft_add_server(Server &IrcServ, int socketFd)
{
	pollfd pfd;

	pfd.fd = socketFd;
	pfd.events = POLLIN;
	pfd.revents = 0;
	IrcServ.getPollFds().push_back(pfd);
}

static void ft_add_client(Server &IrcServ, int socketFd, sockaddr_in s_addr)
{
	pollfd pfd;
	Client clt(socketFd);

	if (!ft_settings_client(clt, s_addr))
	{
		close(socketFd);
		return ;
	}
	pfd.fd = socketFd;
	pfd.events = POLLIN;
	pfd.revents = 0;
	IrcServ.getPollFds().push_back(pfd);
	IrcServ.setMapClient(socketFd, clt);
}

static void ft_activ_poll(Server &IrcServ)
{
	for (int i = IrcServ.getPollFds().size() - 1; i >= 0; i--)
	{
		if (IrcServ.getPollFds()[i].revents == 0)
			continue ;
		if (i == 0)
		{
			int			ret_acc;
			sockaddr_in	s_addr;
			socklen_t	s_len = sizeof(s_addr);

			if ((ret_acc = accept(IrcServ.getSocket(), (sockaddr *)&s_addr, &s_len)) < 0)
			{
				std::cerr << "Error: accept failed\n";
				continue ;
			}
			ft_add_client(IrcServ, ret_acc, s_addr);
		}
		else
		{
			int		socket = IrcServ.getPollFds()[i].fd;
			int		revents = IrcServ.getPollFds()[i].revents;
			std::map<int, Client>::iterator		it = IrcServ.getAllMapClient().find(socket);

			if (it == IrcServ.getAllMapClient().end())
				continue ;
			if (revents & POLLIN)
				IrcServ.ft_receiv(i);
			if ((revents & POLLOUT) && !it->second.getToClose())
				IrcServ.ft_send(i);
			if (revents & (POLLHUP | POLLERR | POLLNVAL))
				it->second.markToClose("Connection reset by peer");
		}
	}
}

static void ft_start_serv(Server &IrcServ)
{
	while (!g_stop)
	{
		int	ret_poll;

		ret_poll = poll(&IrcServ.getPollFds()[0], IrcServ.getPollFds().size(), -1);
		if (ret_poll < 0)
		{
			if (errno == EINTR)
				continue ;
			throw ServerException("Error: poll failed");
		}
		if (ret_poll > 0)
			ft_activ_poll(IrcServ);
		IrcServ.ft_purge_closed();
	}
}

static void ft_set_server_ready(Server &IrcServ)
{
	sockaddr_in server_addr;

	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(IrcServ.getPort());
	server_addr.sin_addr.s_addr = INADDR_ANY;
	if (bind(IrcServ.getSocket(), (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
		throw ServerException("Error: bind failed");
	if (listen(IrcServ.getSocket(), SOMAXCONN) < 0)
		throw ServerException("Error: listen failed");
}

static void ft_init_server(Server &IrcServ)
{
	const int opt = 1;

	IrcServ.setSocket();
	if (setsockopt(IrcServ.getSocket(), SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
		throw ServerException("Error: setsockopt failed");
	if (fcntl(IrcServ.getSocket(), F_SETFL, O_NONBLOCK) < 0)
		throw ServerException("Error: fcntl F_SETFL failed");
	ft_set_server_ready(IrcServ);
}

static void ft_close_all(Server &srv)
{
	std::map<int, Client>::iterator	it;

	for (it = srv.getAllMapClient().begin(); it != srv.getAllMapClient().end(); ++it)
		close(it->first);
	srv.getAllMapClient().clear();
	if (srv.getSocket() >= 0)
		close(srv.getSocket());
}

Server::Server(char **argv): _socketServ(-1)
{
	std::string s_pass = argv[2];

	_passwrd = s_pass;
	_port = atoi(argv[1]);
	_name = "IrcServer";
	signal(SIGINT, ft_signal_handler);
	signal(SIGTERM, ft_signal_handler);
	signal(SIGQUIT, ft_signal_handler);
	signal(SIGPIPE, SIG_IGN);
	this->setMapCmd();
	try
	{
		ft_init_server(*this);
		ft_add_server(*this, this->_socketServ);
		ft_start_serv(*this);
	}
	catch (...)
	{
		ft_close_all(*this);
		throw ;
	}
}

Server::~Server()
{
	ft_close_all(*this);
}

void Server::setMapCmd()
{
	this->_MapCmd["JOIN"] = cmdJoin;
	this->_MapCmd["PART"] = cmdPart;
	this->_MapCmd["TOPIC"] = cmdTopic;
	this->_MapCmd["KICK"] = cmdKick;
	this->_MapCmd["INVITE"] = cmdInvite;
	this->_MapCmd["MODE"] = cmdMode;
	this->_MapCmd["PRIVMSG"] = cmdPrivMsg;
	this->_MapCmd["NICK"] = cmdNick;
	this->_MapCmd["QUIT"] = cmdQuit;
	this->_MapCmd["PING"] = cmdPing;
	this->_MapCmd["WHO"] = cmdWho;
}

void Server::setMapClient(int socketClt, Client clt)
{
	this->_MapClient[socketClt] = clt;
}

Client &Server::getMapClient(int socketClt)
{
	return (this->_MapClient[socketClt]);
}

std::map<int, Client>	&Server::getAllMapClient()
{
	return (this->_MapClient);
}

std::map<std::string, Channel>	&Server::getAllMapChannel()
{
	return (this->_MapChannel);
}

void Server::setSocket()
{
	if ((_socketServ = socket(AF_INET, SOCK_STREAM, 0)) < 0)
		throw ServerException("Error: Can't create the server's socket");
}

int Server::getSocket() const
{
	return (this->_socketServ);
}

int Server::getPort() const
{
	return (this->_port);
}

std::vector<pollfd> &Server::getPollFds()
{
	return (this->_pollfds);
}

std::string Server::getName() const
{
	return (this->_name);
}

std::string	Server::getPassWord()const
{
	return (this->_passwrd);
}

Client *Server::ft_findByNick(const std::string nick)
{
	std::map<int, Client>::iterator	it;
	std::string						targetnick = ft_to_lower(nick);

	if (nick.empty())
		return (NULL);

	for (it = this->_MapClient.begin(); it != this->_MapClient.end(); it++)
	{
		
		if (ft_to_lower(it->second.getNick()) == targetnick)
			return (&it->second);
	}
	return (NULL);
}

Channel *Server::ft_createChannel(const std::string param)
{
	std::string	key = ft_to_lower(param);

	this->_MapChannel[key] = Channel(param);
	return (&this->_MapChannel[key]);
}

Channel *Server::ft_findChannel(const std::string param)
{
	std::map<std::string, Channel>::iterator	it;

	it = this->_MapChannel.find(ft_to_lower(param));
	if (it != this->_MapChannel.end())
		return (&it->second);
	return (NULL);
}

void Server::ft_removeChannel(const std::string param)
{
	this->_MapChannel.erase(ft_to_lower(param));
}
