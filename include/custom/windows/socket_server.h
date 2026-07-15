#ifndef SOCKET_SERVER_H
#define SOCKET_SERVER_H

#include <string>

#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")


class SocketServer {
    private:
        int _port;

        int _fd = -1;

    public:
        explicit SocketServer(int port) : _port(port) {}


        ~SocketServer() {
            close();
        }


        bool start() {
            _fd = socket(AF_INET, SOCK_STREAM, 0);
            if (_fd < 0) {
                return false;
            }

            int opt = 1;

            setsockopt(
                _fd, SOL_SOCKET, SO_REUSEADDR,
                reinterpret_cast<char*>(&opt), sizeof(opt)
            );

            sockaddr_in addr{};
            addr.sin_family = AF_INET;
            addr.sin_addr.s_addr = INADDR_ANY;
            addr.sin_port = htons(_port);

            if (::bind(_fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
                close();

                return false;
            }

            if (listen(_fd, 1) < 0) {
                close();

                return false;
            }

            return true;
        }


        int accept() {
            return ::accept(_fd, nullptr, nullptr);
        }


        std::string recv_data(int client_fd) {
            char buffer[256];

            int n = ::recv(client_fd, buffer, sizeof(buffer) - 1, 0);
            if (n <= 0) {
                return "";
            }

            buffer[n] = '\0';

            return std::string(buffer);
        }


        void close() {
            if (_fd >= 0) {
                closesocket(_fd);

                _fd = -1;
            }
        }
};

#endif
