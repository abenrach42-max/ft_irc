/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenrach <abenrach@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 14:31:09 by abenrach          #+#    #+#             */
/*   Updated: 2026/12/14 16:21:07 by abenrach         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "Utils.hpp"

int main(int ac, char **av)
{
    if (ac != 3)
    {
        std::cout << "Error: Not valid argument (./ircserv <port> <password>)" << std::endl;
        return (1);
    }
    try
    {
        Server server(av[1], av[2]);
        server.parse_argument();
        server.create_sock_serv();
        // a partir de la c'est un test
        sockaddr_storage    client_addr;
        socklen_t           client_len = sizeof(client_addr);
        int client_fd = accept(server.getSocketFd(), reinterpret_cast<sockaddr *>(&client_addr), &client_len);
        if (client_fd < 0)
            throw std::runtime_error("Error accept fail");
        std::string read_buffer;
        while (true)
        {
            char buffer[512];
            std::memset(buffer, 0, sizeof(buffer));
            ssize_t bytes = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
            if (bytes <= 0)
            {
                std::cout << "Le client a quitte" << std::endl;
                break;
            }
            buffer[bytes] = '\0';
            read_buffer += buffer;
            size_t pos;
            while ((pos = read_buffer.find('\n')) != std::string::npos)
            {
                std::string line = read_buffer.substr(0, pos);
                read_buffer.erase(0, pos + 1);
                if (!line.empty() && line[line.size() - 1] == '\r')
                    line.erase(line.size() - 1);
                std::cout << "Commande recu : " << line << std::endl;   
                if (line == "CAP LS 302" || line == "CAP LS")
                {
                    std::string reply = ":server.irc CAP * LS :\r\n";
                    send(client_fd, reply.c_str(), reply.size(), 0);
                }
                if (line == "CAP END")
                    continue;
            }
        }
    }
    catch (std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }
    return (0);
}