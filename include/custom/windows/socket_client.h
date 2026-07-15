#ifndef SOCKET_CLIENT_H
#define SOCKET_CLIENT_H

#include <string>

#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")


class SocketClient {
    private:
        const char* _host;
        int _port;

        int _fd = -1;


        void close_fd() {
            if (_fd >= 0) {
                closesocket(_fd);
                _fd = -1;
            }
        }

    public:
        SocketClient(const char* host, int port) : _host(host), _port(port) {}


        ~SocketClient() {
            disconnect();
        }


        bool connect() {
            _fd = socket(AF_INET, SOCK_STREAM, 0);
            if (_fd < 0) {
                return false;
            }

            sockaddr_in addr{};
            addr.sin_family = AF_INET;
            addr.sin_port = htons(_port);

            inet_pton(AF_INET, _host, &addr.sin_addr);

            if (::connect(_fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
                close_fd();

                return false;
            }

            return true;
        }


        bool send_data(const std::string& data) {
            if (_fd < 0) {
                return false;
            }

            int sent = ::send(_fd, data.c_str(), data.size(), 0);

            return sent > 0;
        }


        bool is_connected() const {
            return _fd >= 0;
        }


        void disconnect() {
            close_fd();
        }
};

#endif
