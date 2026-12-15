#ifndef REPLIES_HPP
# define REPLIES_HPP

# include <string>

# define RPL_WELCOME_CODE "001"
# define RPL_CHANNELMODEIS_CODE "324"
# define RPL_NOTOPIC_CODE "331"
# define RPL_TOPIC_CODE "332"
# define RPL_INVITING_CODE "341"
# define RPL_NAMREPLY_CODE "353"
# define RPL_ENDOFNAMES_CODE "366"
# define ERR_NOSUCHNICK_CODE "401"
# define ERR_NOSUCHCHANNEL_CODE "403"
# define ERR_CANNOTSENDTOCHAN_CODE "404"
# define ERR_NORECIPIENT_CODE "411"
# define ERR_NOTEXTTOSEND_CODE "412"
# define ERR_UNKNOWNCOMMAND_CODE "421"
# define ERR_NONICKNAMEGIVEN_CODE "431"
# define ERR_ERRONEUSNICKNAME_CODE "432"
# define ERR_NICKNAMEINUSE_CODE "433"
# define ERR_USERNOTINCHANNEL_CODE "441"
# define ERR_NOTONCHANNEL_CODE "442"
# define ERR_USERONCHANNEL_CODE "443"
# define ERR_NOTREGISTERED_CODE "451"
# define ERR_NEEDMOREPARAMS_CODE "461"
# define ERR_ALREADYREGISTRED_CODE "462"
# define ERR_PASSWDMISMATCH_CODE "464"
# define ERR_CHANNELISFULL_CODE "471"
# define ERR_UNKNOWNMODE_CODE "472"
# define ERR_INVITEONLYCHAN_CODE "473"
# define ERR_BADCHANNELKEY_CODE "475"
# define ERR_CHANOPRIVSNEEDED_CODE "482"
# define RPL_UMODEIS_CODE "221"
# define RPL_ENDOFWHO_CODE "315"
# define RPL_WHOREPLY_CODE "352"
# define ERR_USERSDONTMATCH_CODE "502"

namespace Replies
{
	inline std::string	numeric(const std::string &server, const std::string &code,
						const std::string &nick, const std::string &args)
	{
		std::string	target = nick;

		if (target.empty())
			target = "*";
		return (":" + server + " " + code + " " + target + " " + args);
	}

	inline std::string	RPL_WELCOME(const std::string &server, const std::string &nick, const std::string &prefix)
	{
		return (numeric(server, RPL_WELCOME_CODE, nick,
			":Welcome to the IRC Network " + prefix));
	}

	inline std::string	RPL_CHANNELMODEIS(const std::string &server, const std::string &nick, const std::string &channel, const std::string &modes)
	{
		return (numeric(server, RPL_CHANNELMODEIS_CODE, nick,
			channel + " " + modes));
	}

	inline std::string	RPL_NOTOPIC(const std::string &server, const std::string &nick, const std::string &channel)
	{
		return (numeric(server, RPL_NOTOPIC_CODE, nick,
			channel + " :No topic is set"));
	}

	inline std::string	RPL_TOPIC(const std::string &server, const std::string &nick, const std::string &channel, const std::string &topic)
	{
		return (numeric(server, RPL_TOPIC_CODE, nick,
			channel + " :" + topic));
	}

	inline std::string	RPL_INVITING(const std::string &server, const std::string &nick, const std::string &target, const std::string &channel)
	{
		return (numeric(server, RPL_INVITING_CODE, nick,
			target + " " + channel));
	}

	inline std::string	RPL_NAMREPLY(const std::string &server, const std::string &nick, const std::string &channel, const std::string &names)
	{
		return (numeric(server, RPL_NAMREPLY_CODE, nick,
			"= " + channel + " :" + names));
	}

	inline std::string	RPL_ENDOFNAMES(const std::string &server, const std::string &nick, const std::string &channel)
	{
		return (numeric(server, RPL_ENDOFNAMES_CODE, nick,
			channel + " :End of /NAMES list"));
	}

	inline std::string	ERR_NOSUCHNICK(const std::string &server, const std::string &nick, const std::string &target)
	{
		return (numeric(server, ERR_NOSUCHNICK_CODE, nick,
			target + " :No such nick/channel"));
	}

	inline std::string	ERR_NOSUCHCHANNEL(const std::string &server, const std::string &nick, const std::string &channel)
	{
		return (numeric(server, ERR_NOSUCHCHANNEL_CODE, nick,
			channel + " :No such channel"));
	}

	inline std::string	ERR_CANNOTSENDTOCHAN(const std::string &server, const std::string &nick, const std::string &channel)
	{
		return (numeric(server, ERR_CANNOTSENDTOCHAN_CODE, nick,
			channel + " :Cannot send to channel"));
	}

	inline	std::string ERR_NORECIPIENT(const std::string &server, const std::string &nick, const std::string &command)
	{
		return (numeric(server, ERR_NORECIPIENT_CODE, nick,
			":No recipient given (" + command + ")"));
	}

	inline	std::string ERR_NOTEXTTOSEND(const std::string &server, const std::string &nick)
	{
		return (numeric(server, ERR_NOTEXTTOSEND_CODE, nick,
			":No text to send"));
	}

	inline std::string	ERR_UNKNOWNCOMMAND(const std::string &server, const std::string &nick, const std::string &command)
	{
		return (numeric(server, ERR_UNKNOWNCOMMAND_CODE, nick,
			command + " :Unknown command"));
	}

	inline std::string	ERR_NONICKNAMEGIVEN(const std::string &server, const std::string &nick)
	{
		return (numeric(server, ERR_NONICKNAMEGIVEN_CODE, nick,
			":No nickname given"));
	}

	inline std::string	ERR_ERRONEUSNICKNAME(const std::string &server, const std::string &nick, const std::string &badNick)
	{
		return (numeric(server, ERR_ERRONEUSNICKNAME_CODE, nick,
			badNick + " :Erroneous nickname"));
	}

	inline std::string	ERR_NICKNAMEINUSE(const std::string &server, const std::string &nick, const std::string &badNick)
	{
		return (numeric(server, ERR_NICKNAMEINUSE_CODE, nick,
			badNick + " :Nickname is already in use"));
	}

	inline std::string	ERR_USERNOTINCHANNEL(const std::string &server, const std::string &nick, const std::string &target, const std::string &channel)
	{
		return (numeric(server, ERR_USERNOTINCHANNEL_CODE, nick,
			target + " " + channel + " :They aren't on that channel"));
	}

	inline std::string	ERR_NOTONCHANNEL(const std::string &server, const std::string &nick, const std::string &channel)
	{
		return (numeric(server, ERR_NOTONCHANNEL_CODE, nick,
			channel + " :You're not on that channel"));
	}

	inline std::string	ERR_USERONCHANNEL(const std::string &server, const std::string &nick, const std::string &target, const std::string &channel)
	{
		return (numeric(server, ERR_USERONCHANNEL_CODE, nick,
			target + " " + channel + " :is already on channel"));
	}

	inline std::string	ERR_NOTREGISTERED(const std::string &server, const std::string &nick)
	{
		return (numeric(server, ERR_NOTREGISTERED_CODE, nick,
			":You have not registered"));
	}

	inline std::string	ERR_NEEDMOREPARAMS(const std::string &server, const std::string &nick, const std::string &command)
	{
		return (numeric(server, ERR_NEEDMOREPARAMS_CODE, nick,
			command + " :Not enough parameters"));
	}

	inline std::string	ERR_ALREADYREGISTRED(const std::string &server, const std::string &nick)
	{
		return (numeric(server, ERR_ALREADYREGISTRED_CODE, nick,
			":You may not reregister"));
	}

	inline std::string	ERR_PASSWDMISMATCH(const std::string &server, const std::string &nick)
	{
		return (numeric(server, ERR_PASSWDMISMATCH_CODE, nick,
			":Password incorrect"));
	}

	inline std::string	ERR_CHANNELISFULL(const std::string &server, const std::string &nick, const std::string &channel)
	{
		return (numeric(server, ERR_CHANNELISFULL_CODE, nick,
			channel + " :Cannot join channel (+l)"));
	}

	inline std::string	ERR_UNKNOWNMODE(const std::string &server, const std::string &nick, char mode)
	{
		return (numeric(server, ERR_UNKNOWNMODE_CODE, nick,
			std::string(1, mode) + " :is unknown mode char to me"));
	}

	inline std::string	ERR_INVITEONLYCHAN(const std::string &server, const std::string &nick, const std::string &channel)
	{
		return (numeric(server, ERR_INVITEONLYCHAN_CODE, nick,
			channel + " :Cannot join channel (+i)"));
	}

	inline std::string	ERR_BADCHANNELKEY(const std::string &server, const std::string &nick, const std::string &channel)
	{
		return (numeric(server, ERR_BADCHANNELKEY_CODE, nick,
			channel + " :Cannot join channel (+k)"));
	}

	inline std::string	ERR_CHANOPRIVSNEEDED(const std::string &server, const std::string &nick, const std::string &channel)
	{
		return (numeric(server, ERR_CHANOPRIVSNEEDED_CODE, nick,
			channel + " :You're not channel operator"));
	}
	

	inline std::string	RPL_UMODEIS(const std::string &server, const std::string &nick, const std::string &modes)
	{
		return (numeric(server, RPL_UMODEIS_CODE, nick, modes));
	}

	inline std::string	RPL_ENDOFWHO(const std::string &server, const std::string &nick, const std::string &mask)
	{
		return (numeric(server, RPL_ENDOFWHO_CODE, nick,
			mask + " :End of /WHO list"));
	}

	inline std::string	RPL_WHOREPLY(const std::string &server, const std::string &nick, const std::string &channel,
						const std::string &user, const std::string &host, const std::string &target,
						const std::string &flags, const std::string &realname)
	{
		return (numeric(server, RPL_WHOREPLY_CODE, nick,
			channel + " " + user + " " + host + " " + server + " " + target + " " + flags + " :0 " + realname));
	}

	inline std::string	ERR_USERSDONTMATCH(const std::string &server, const std::string &nick)
	{
		return (numeric(server, ERR_USERSDONTMATCH_CODE, nick,
			":Cannot change mode for other users"));
	}
}

#endif
