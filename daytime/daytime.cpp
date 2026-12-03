#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main(int argc, char* argv[]) {
    // По умолчанию используем сервер кафедры, но можно передать свой IP
    const char* server_ip = (argc > 1) ? argv[1] : "172.16.40.1";
    int port = 13; // Порт службы daytime

    // 1. Создание UDP сокета
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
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

    // 3. Отправка запроса
    const char* msg = "query";
    if (sendto(sockfd, msg, std::strlen(msg), 0, 
               (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "Ошибка отправки запроса" << std::endl;
        close(sockfd);
        return 1;
    }

    // 4. Получение ответа
    char buffer[BUFFER_SIZE] = {0};
    struct sockaddr_in from_addr;
    socklen_t from_len = sizeof(from_addr);
    
    ssize_t bytes_received = recvfrom(sockfd, buffer, BUFFER_SIZE - 1, 0, 
                                      (struct sockaddr*)&from_addr, &from_len);
    if (bytes_received < 0) {
        std::cerr << "Ошибка получения данных" << std::endl;
    } else {
        std::cout << "Ответ сервера Daytime: " << buffer << std::endl;
    }

    // 5. Закрытие сокета
    close(sockfd);
    return 0;
}
