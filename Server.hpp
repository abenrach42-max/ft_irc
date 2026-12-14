/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenrach <abenrach@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 14:31:14 by abenrach          #+#    #+#             */
/*   Updated: 2026/12/14 16:19:39 by abenrach         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
# define SERVER_HPP

# define _POSIX_C_SOURCE 200112L

#include <iostream>
#include <exception>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cstdlib>
#include <unistd.h>
#include <cstring>
#include <string>
#include <netdb.h>

class   Server
{
    private:
        std::string _port_str;
        unsigned int    _port;
        std::string _password;
        int         _socket_fd;
        addrinfo    *_info_addr;
    public:
        Server(char *port, char *password);
        ~Server(void);
        void    create_sock_serv(void);
        void    parse_argument(void);
        int getSocketFd(void);
};

#endif