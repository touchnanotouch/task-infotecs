#include <iostream>
#include <string>
#include <thread>
#include <atomic>

#include "lib.h"
#include "message_queue.h"
#include "socket_client.h"

#pragma comment(lib, "ws2_32.lib")


const char* HOST = "127.0.0.1";
const int PORT = 8000;


class Program1 {
    private:
        MessageQueue<std::string> _queue;
        MessageQueue<bool> _done;

        SocketClient _client;

        std::atomic<bool> _running{true};


        void wait_for_connection() {
            std::cout << "[info] <wait_for_connection> { Connecting to Program 2 }" << std::endl;

            while (!_client.connect()) {
                std::this_thread::sleep_for(std::chrono::seconds(1));
            }

            std::cout << "[info] <wait_for_connection> { Connected }" << std::endl;
        }


        bool validate(const std::string& str) {
            if (str.size() > 64) {
                return false;
            }

            for (char c : str) {
                if (c < '0' || c > '9') {
                    return false;
                }
            }

            return true;
        }


        void thread_input() {
            std::string input;

            while (true) {
                std::cout << "> ";
                std::getline(std::cin, input);

                if (input.empty()) {
                    continue;
                }

                if (!validate(input)) {
                    std::cout << "[error] <thread_input> { Only digits, max 64 characters }" << std::endl;
                    continue;
                }

                std::string original = input;

                sort_and_replace(input);

                std::cout << "[process] <thread_input> { " << original << " -> " << input << " }" << std::endl;

                _queue.push(input);
                _done.pop();
            }
        }


        void thread_process() {
            while (_running) {
                std::string data = _queue.pop();

                int sum = sum_digits(data);

                std::cout << "[process] <thread_process> { " << data << " -> " << sum << " }" << std::endl;

                std::string sum_str = std::to_string(sum);

                ensure_connected();
                send_with_reconnect(sum_str);

                _done.push(true);
            }
        }


        void ensure_connected() {
            if (_client.is_connected()) {
                return;
            }

            std::cout << "[info] <ensure_connected> { Reconnecting }" << std::endl;

            while (_running && !_client.connect()) {
                std::this_thread::sleep_for(std::chrono::seconds(1));
            }

            std::cout << "[info] <ensure_connected> { Reconnected }" << std::endl;
        }


        void send_with_reconnect(const std::string& data) {
            if (_client.send_data(data)) {
                std::cout << "[send] <send_with_reconnect> { -> " << data << " }" << std::endl;
                return;
            }

            std::cout << "[error] <send_with_reconnect> { Send failed, reconnecting }" << std::endl;

            _client.disconnect();

            ensure_connected();

            if (_running) {
                _client.send_data(data);
                std::cout << "[send] <send_with_reconnect> { -> " << data << " }" << std::endl;
            }
        }

    public:
        Program1() : _client(HOST, PORT) {}


        void run() {
            wait_for_connection();

            std::thread input_thread(&Program1::thread_input, this);
            std::thread process_thread(&Program1::thread_process, this);

            input_thread.join();

            _running = false;

            process_thread.join();
        }
};


int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    Program1 app;
    app.run();

    WSACleanup();

    return 0;
}
