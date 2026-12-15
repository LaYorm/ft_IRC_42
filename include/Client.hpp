/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pthibaud <pthibaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 12:40:40 by yorimek           #+#    #+#             */
/*   Updated: 2026/11/13 19:13:07 by pthibaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP
# define CLIENT_HPP

#include <string>
#include "Replies.hpp"

class Client
{
	private:
		std::string	_username;
		std::string	_realname;
		std::string	_nick;
		std::string	_hostname;
		std::string	_buffer;
		std::string	_outBuffer;
		std::string	_close_reason;
		int			_socketClient;
		bool		_is_registered;
		bool		_check_passwrd;
		bool		_check_user;
		bool		_check_nick;
		bool		_to_close;
		
	public:
		Client();
		~Client();
		Client(const Client &copy);
		Client	&operator=(const Client &other);
		Client(int clientSkt);


		std::string	getNick();
		std::string	getRealName();
		std::string	getUserName();
		std::string	getHostname();
		int			getSocket();
		bool		getIsRegistered();
		bool		getToClose();
		bool		getCheckPass();
		bool		getCheckUser();
		bool		getCheckNick();
		void		setCheckPass(bool status);
		void		setCheckUser(bool status);
		void		setCheckNick(bool status);
		void		setBuffer(char *buf, int n_bytes);
		void		setHostname(char *ip);
		void		setNick(std::string newnick);
		void		setUserName(std::string username);
		void		setRealName(std::string realname);
		void		setRegistered(bool status);
		std::string	&getBuffer();
		std::string	&getBufferOut();
		std::string	getPrefix();
		const std::string	&getCloseReason();
		void		appendOut(const std::string &rep);
		void		markToClose(const std::string &reason);
};

#endif