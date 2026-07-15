#include <iostream>
#include <string>

#include "lib.h"
#include "socket_server.h"


const char* SOCKET_PATH = "/tmp/program2.sock";


class Program2 {
    private:
        SocketServer _server;


        void handle_client(int client_fd) {
            while (true) {
                std::string data = _server.recv_data(client_fd);

                if (data.empty()) {
                    break;
                }

                std::cout << "[recv] <handle_client> { <- " << data << " }" << std::endl;

                if (check_divisible(data)) {
                    std::cout << "[ok] <handle_client> { sum = " << data << " ( divisible by 32 ) }" << std::endl;
                } else {
                    std::cout << "[error] <handle_client> { sum = " << data << " ( not divisible by 32 or too short ) }" << std::endl;
                }
            }

            ::close(client_fd);

            std::cout << "[info] <handle_client> { Program 1 disconnected }" << std::endl;
        }

    public:
        Program2() : _server(SOCKET_PATH) {}


        void run() {
            if (!_server.start()) {
                std::cerr << "[error] <run> { Failed to start server }" << std::endl;
                return;
            }

            std::cout << "[info] <run> { Waiting for Program 1 on " << SOCKET_PATH << " }" << std::endl;

            while (true) {
                int client_fd = _server.accept();

                if (client_fd < 0) {
                    continue;
                }

                std::cout << "[info] <run> { Program 1 connected }" << std::endl;

                handle_client(client_fd);
            }
        }
};


int main() {
    Program2 app;
    app.run();

    return 0;
}
