#include <iostream>
#include <cstring>
#include <string>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main(int argc, char* argv[]) {
    // По умолчанию используем сервер кафедры
    const char* server_ip = (argc > 1) ? argv[1] : "172.16.40.1";
    int port = 7; // Порт службы echo

    // 1. Создание TCP сокета
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        std::cerr << "Ошибка создания сокета" << std::endl;
        return 1;
    }

    // 2. Настройка адреса сервера
    struct sockaddr_in server_addr;
    std::memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);

    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        std::cerr << "Ошибка: неверный IP-адрес" << std::endl;
        close(sockfd);
        return 1;
    }

    // 3. Установка TCP соединения
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "Ошибка подключения к серверу" << std::endl;
        close(sockfd);
        return 1;
    }

    std::cout << "Подключение к " << server_ip << " установлено." << std::endl;
    std::cout << "Введите сообщение (для выхода введите 'exit'):" << std::endl;

    std::string message;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, message);

        if (message == "exit") break;
        if (message.empty()) continue;

        // 4. Отправка данных
        ssize_t sent = send(sockfd, message.c_str(), message.length(), 0);
        if (sent < 0) {
            std::cerr << "Ошибка отправки" << std::endl;
            break;
        }

        // 5. Получение ответа (эха)
        char buffer[BUFFER_SIZE] = {0};
        ssize_t bytes_received = recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
        if (bytes_received <= 0) {
            std::cerr << "Соединение закрыто или ошибка получения" << std::endl;
            break;
        }
        
        std::cout << "Получено эхо: " << buffer << std::endl;
    }

    // 6. Закрытие соединения
    close(sockfd);
    return 0;
}
