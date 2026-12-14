/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenrach <abenrach@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:34:41 by abenrach          #+#    #+#             */
/*   Updated: 2026/12/14 16:15:26 by abenrach         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP
# define CLIENT_HPP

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

class   Client
{
    private:
        int _client_fd;
        sockaddr_storage    _client_addr;
        socklen_t           _client_len;
    public:
        Client(void);
        ~Client(void);
};

#endif