/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yorimek <yorimek@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 13:11:09 by yorimek           #+#    #+#             */
/*   Updated: 2026/10/27 11:47:39 by yorimek          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/Parsing.hpp"

static void	ft_check_port(char *port)
{
	size_t	i = 0;
	int		portVal;

	while (port[i])
	{
		if (!isdigit(static_cast<unsigned char>(port[i])))
			throw ParsingException("Error: port must contain only digit");
		i++;
		if (i > 5)
			throw ParsingException("Error: port can't have more than 5 digit");
	}
	portVal = atoi(port);
	if (portVal < 1024 || portVal > 49151)
		throw ParsingException("Error: port value is out of range (1024 <= portValue <= 49151)");
}

void	ft_pars_arg(char **argv)
{
	ft_check_port(argv[1]);
	std::string	passwrd = argv[2];
	if (passwrd.empty())
		throw ParsingException("Error: The password can't be empty.");
	return ;
}