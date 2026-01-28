#include <iostream>
#include <string>
#include <cstring>
#include <cstdlib>
#include <system_error>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>

constexpr int DAYTIME_PORT = 13;
constexpr size_t BUFFER_SIZE = 1024;

class SocketGuard {
private:
    int fd;
public:
    explicit SocketGuard(int socket_fd) : fd(socket_fd) {}
    ~SocketGuard() {
        if (fd >= 0) {
            close(fd);
        }
    }
    SocketGuard(const SocketGuard&) = delete;
    SocketGuard& operator=(const SocketGuard&) = delete;
};

void print_usage(const char* program_name) {
    std::cerr << "Использование: " << program_name 
              << " <IP-адрес сервера>" << std::endl;
}

int main(int argc, char* argv[]) {
    // Проверка аргументов командной строки
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    // Создание UDP сокета
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        std::cerr << "Ошибка создания сокета: " 
                  << std::strerror(errno) << std::endl;
        return EXIT_FAILURE;
    }
    
    SocketGuard socket_guard(sockfd); // RAII для автоматического закрытия сокета

    // Заполнение структуры адреса сервера
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(DAYTIME_PORT);

    // Преобразование IP-адреса
    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) != 1) {
        std::cerr << "Ошибка преобразования IP-адреса: " 
                  << std::strerror(errno) << std::endl;
        return EXIT_FAILURE;
    }

    std::cout << "Подключаемся к daytime серверу " 
              << argv[1] << ":" << DAYTIME_PORT << std::endl;

    // Отправка пустой датаграммы
    if (sendto(sockfd, "", 0, 0,
               reinterpret_cast<sockaddr*>(&server_addr),
               sizeof(server_addr)) < 0) {
        std::cerr << "Ошибка отправки данных: " 
                  << std::strerror(errno) << std::endl;
        return EXIT_FAILURE;
    }

    // Получение ответа от сервера
    char buffer[BUFFER_SIZE];
    socklen_t addr_len = sizeof(server_addr);
    
    ssize_t n = recvfrom(sockfd, buffer, BUFFER_SIZE - 1, 0,
                        reinterpret_cast<sockaddr*>(&server_addr),
                        &addr_len);

    if (n < 0) {
        std::cerr << "Ошибка получения данных: " 
                  << std::strerror(errno) << std::endl;
        return EXIT_FAILURE;
    }

    // Добавление нулевого терминатора и вывод результата
    buffer[n] = '\0';
    std::cout << "Текущее время: " << buffer;

    return EXIT_SUCCESS;
}
