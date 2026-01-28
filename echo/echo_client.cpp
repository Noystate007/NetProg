#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Использование: " << argv[0] 
                  << " <IP> <сообщение>" << std::endl;
        return 1;
    }

    // Создание сокета
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        std::cerr << "Ошибка сокета" << std::endl;
        return 1;
    }

    // Настройка адреса сервера
    sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(7);
    
    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
        std::cerr << "Неверный IP" << std::endl;
        close(sock);
        return 1;
    }

    // Подключение
    if (connect(sock, (sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "Ошибка подключения" << std::endl;
        close(sock);
        return 1;
    }

    std::cout << "Подключено к " << argv[1] << ":7" << std::endl;

    // Отправка сообщения
    std::string msg = argv[2];
    send(sock, msg.c_str(), msg.length(), 0);
    std::cout << "Отправлено: " << msg << std::endl;

    // Получение ответа
    char buffer[1024];
    int n = recv(sock, buffer, sizeof(buffer) - 1, 0);
    if (n > 0) {
        buffer[n] = '\0';
        std::cout << "Получено: " << buffer << std::endl;
    }

    close(sock);
    return 0;
}
