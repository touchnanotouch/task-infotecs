#ifndef SOCKET_SERVER_H
#define SOCKET_SERVER_H

#include <string>

#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>


class SocketServer {
    private:
        const char* _path;

        int _fd = -1;

    public:
        explicit SocketServer(const char* path) : _path(path) {}


        ~SocketServer() {
            close();
        }


        bool start() {
            _fd = socket(AF_UNIX, SOCK_STREAM, 0);
            if (_fd < 0) {
                return false;
            }

            unlink(_path);

            sockaddr_un addr{};
            addr.sun_family = AF_UNIX;

            strncpy(addr.sun_path, _path, sizeof(addr.sun_path) - 1);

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

            ssize_t n = ::recv(client_fd, buffer, sizeof(buffer) - 1, 0);
            if (n <= 0) {
                return "";
            }

            buffer[n] = '\0';

            return std::string(buffer);
        }


        void close() {
            if (_fd >= 0) {
                ::close(_fd);

                _fd = -1;
            }

            if (_path) {
                unlink(_path);
            }
        }
};

#endif
