/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Parsing.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yorimek <yorimek@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 13:03:11 by yorimek           #+#    #+#             */
/*   Updated: 2026/10/21 13:31:40 by yorimek          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_HPP
# define PARSING_HPP

#include <exception>
#include <string>
#include <iostream>
#include <cstdlib>

void	ft_pars_arg(char **argv);

class ParsingException: public std::exception
{
	private:
		std::string	_message;
	public:
		ParsingException(const std::string msg): _message(msg){}
		virtual ~ParsingException() throw(){}
		virtual const char *what() const throw()
		{
			return (_message.c_str());
		}
};

#endif