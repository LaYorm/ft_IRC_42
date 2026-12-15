/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yorimek <yorimek@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 12:56:43 by yorimek           #+#    #+#             */
/*   Updated: 2026/10/27 10:08:42 by yorimek          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/Parsing.hpp"
#include "../include/Server.hpp"

int	main(int argc, char **argv)
{
	try
	{
		if (argc != 3)
			throw ParsingException("Invalid input. Expected: ./ircserv <port> <password>");
		ft_pars_arg(argv);
		Server ircserv(argv);
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
		return (1);
	}
	return (0);
}