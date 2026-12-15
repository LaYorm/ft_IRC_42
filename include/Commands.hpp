/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Commands.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yorimek <yorimek@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/27 11:49:56 by yorimek           #+#    #+#             */
/*   Updated: 2026/11/13 15:59:19 by yorimek          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COMMANDS_HPP
#define COMMANDS_HPP

class Server;
class Client;
class Message;

#include <iostream>
#include <string>
#include <vector>

//---------------Commande Channel-------------//
void	cmdJoin(Server &srv, Client &c, const Message &m);
void	cmdPart(Server &srv, Client &c, const Message &m);
void	cmdTopic(Server &srv, Client &c, const Message &m);
void	cmdKick(Server &srv, Client &c, const Message &m);
void	cmdInvite(Server &srv, Client &c, const Message &m);
void    cmdMode(Server &srv, Client &c, const Message &m);
void	cmdPrivMsg(Server &srv, Client &clt, const Message &msg);


//---------------Commande Client-------------//
void		cmdPass(Server &srv, Client &clt, const Message &msg);
void		cmdNick(Server &srv, Client &clt, const Message &msg);
void		cmdUser(Server &srv, Client &clt, const Message &msg);
void		cmdQuit(Server &srv, Client &clt, const Message &msg);
void		cmdPing(Server &srv, Client &clt, const Message &msg);
void		cmdWho(Server &srv, Client &clt, const Message &msg);

bool 		ft_is_valid_nick(std::string nick);
std::vector<std::string>	ft_split_csv(const std::string &str);
std::string ft_to_lower(const std::string or_nick);
void		ft_remove_clt_from_all_channel(Server &srv, Client &clt, const std::string exit_msg);
void		ft_remove_fdclt_from_pollfd(Server &srv, int socket_clt);

#endif