#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>

#ifdef TCP_MODE//выбираем протокол
constexpr bool tcp = true;
#else
constexpr bool tcp = false;
#endif

int error(const char* operation) {
    std::cerr << operation << " error " << WSAGetLastError() << '\n';
    return 1;
}

bool send_line(SOCKET socket, std::string line) {
    line += '\n';//отделяем строки в потоке TCP
    int sent = 0;
    int size = static_cast<int>(line.size());
    while (sent < size) {
        int n = send(socket, line.data() + sent, size - sent, 0);//отправляем остаток строки
        if (n <= 0) return false;
        sent += n;
    }
    return true;
}

int read_line(SOCKET socket, std::string& line) {
    line.clear();
    char ch;
    while (true) {
        int n = recv(socket, &ch, 1, 0);
        if (n <= 0) return n;
        if (ch == '\n') return 1;//конец строки в TCP
        line += ch;
    }
}

#ifdef SERVER_MODE
int serve_udp(SOCKET socket) {
    sockaddr_in client{};
    char buffer[1024];
    while (true) {
        int length = sizeof(client);
        int n = recvfrom(socket, buffer, sizeof(buffer), 0, (sockaddr*)&client, &length);//принимаем одну дейтаграмму
        if (n == SOCKET_ERROR) return error("recvfrom");
        std::string message(buffer, n);
        char ip[INET_ADDRSTRLEN]{};
        inet_ntop(AF_INET, &client.sin_addr, ip, sizeof(ip));
        std::cout << ip << "> " << message << std::endl;
        if (message == "/quit") return 0;//команда выхода
    }
}

int serve_tcp(SOCKET socket) {
    SOCKET peer = accept(socket, nullptr, nullptr);//принимаем подключение клиента
    if (peer == INVALID_SOCKET) return error("accept");
    std::string line;
    int result = 0;
    while (true) {
        int n = read_line(peer, line);
        if (n <= 0) {
            if (n < 0) result = error("recv");
            break;
        }
        std::cout << "Client> " << line << std::endl;
        if (!send_line(peer, line)) {//возвращаем строку клиенту
            result = error("send");
            break;
        }
        if (line == "/quit") break;
    }
    closesocket(peer);
    return result;
}

int serve(SOCKET socket, sockaddr_in address) {
    if (bind(socket, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR)
        return error("bind");
    if (tcp && listen(socket, 1) == SOCKET_ERROR) return error("listen");
    std::cout << (tcp ? "TCP" : "UDP") << " server 127.0.0.1:54000" << std::endl;
    if (tcp) return serve_tcp(socket);
    return serve_udp(socket);
}
#else
int udp_client(SOCKET socket, sockaddr_in address) {
    std::string message;
    while (std::getline(std::cin, message)) {
        if (message.size() > 1024) {
            std::cerr << "UDP limit: 1024 bytes\n";
            continue;
        }
        int size = static_cast<int>(message.size());
        int sent = sendto(socket, message.data(), size, 0,
                          (sockaddr*)&address, sizeof(address));
        if (sent == SOCKET_ERROR) return error("sendto");
        if (message == "/quit") break;
    }
    return 0;
}

int tcp_client(SOCKET socket, sockaddr_in address) {
    if (connect(socket, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR)
        return error("connect");

    std::string message;
    std::string reply;
    while (std::getline(std::cin, message)) {
        if (!send_line(socket, message)) return error("send");
        int received = read_line(socket, reply);//читаем ответ сервера
        if (received < 0) return error("recv");
        if (received == 0) return 1;//сервер закрыл соединение
        std::cout << "Server> " << reply << std::endl;
        if (message == "/quit") break;
    }
    return 0;
}
#endif

int main() {
    WSADATA data{};
    int result = WSAStartup(MAKEWORD(2, 2), &data);
    if (result != 0) {
        std::cerr << "WSAStartup error " << result << '\n';
        return 1;
    }
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(54000);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    SOCKET sock = socket(AF_INET, tcp ? SOCK_STREAM : SOCK_DGRAM, 0);
    if (sock == INVALID_SOCKET) {
        result = error("socket");
    } else {
#ifdef SERVER_MODE
        result = serve(sock, address);
#else
        if (tcp)
            result = tcp_client(sock, address);
        else
            result = udp_client(sock, address);
#endif
        closesocket(sock);
    }
    WSACleanup();
    return result;
}
