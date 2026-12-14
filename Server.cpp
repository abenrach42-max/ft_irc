/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   irc.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenrach <abenrach@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 23:17:40 by abenrach          #+#    #+#             */
/*   Updated: 2026/11/20 23:17:40 by abenrach         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "Utils.hpp"

Server::Server(char *port, char *password)
{
    this->_port_str = std::string(port);
    this->_password = std::string(password);
    this->_info_addr = NULL;
    this->_socket_fd = -1;
}

void    Server::create_sock_serv(void)
{
    this->_socket_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (this->_socket_fd < 0)
        throw std::runtime_error("Error: Creation of socket fail");

    addrinfo    info_addr;
    std::memset(&info_addr, 0, sizeof(info_addr));
    info_addr.ai_family = AF_INET;
    info_addr.ai_socktype = SOCK_STREAM;
    info_addr.ai_flags = AI_PASSIVE;
    if ((getaddrinfo(NULL, intToString(this->_port).c_str(), &info_addr, &(this->_info_addr))) != 0)
        throw std::runtime_error("Error: getaddrinfo fail");

    if (bind(this->_socket_fd, this->_info_addr->ai_addr, this->_info_addr->ai_addrlen) < 0)
        throw std::runtime_error("Error: Bind fail");

    if (listen(this->_socket_fd, SOMAXCONN) < 0)
        throw std::runtime_error("Error: listen fail");

    return ;
}

int Server::getSocketFd(void)
{
    return (this->_socket_fd);
}

Server::~Server(void)
{
    if (this->_socket_fd > -1)
        close(this->_socket_fd);
    if (this->_info_addr != NULL)
        freeaddrinfo(this->_info_addr);
}