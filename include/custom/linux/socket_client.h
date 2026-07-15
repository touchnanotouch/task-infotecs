#ifndef SOCKET_CLIENT_H
#define SOCKET_CLIENT_H

#include <string>

#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>


class SocketClient {
    private:
        const char* _path;

        int _fd = -1;


        void close_fd() {
            if (_fd >= 0) {
                ::close(_fd);

                _fd = -1;
            }
        }

    public:
        explicit SocketClient(const char* path) : _path(path) {}


        ~SocketClient() {
            disconnect();
        }


        bool connect() {
            _fd = socket(AF_UNIX, SOCK_STREAM, 0);
            if (_fd < 0) {
                return false;
            }

            sockaddr_un addr{};
            addr.sun_family = AF_UNIX;

            strncpy(addr.sun_path, _path, sizeof(addr.sun_path) - 1);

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

            ssize_t sent = ::send(_fd, data.c_str(), data.size(), 0);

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
