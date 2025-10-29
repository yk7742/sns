#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8810
#define BUFFER_SIZE 1024

struct server_info {
    int sockfd;
    struct sockaddr_in server_addr;
    socklen_t addr_len;
};

void *receive_messages(void *arg) {
    struct server_info *info = (struct server_info *)arg;
    char buffer[BUFFER_SIZE];
    int len;
    
    while (1) {
        len = recvfrom(info->sockfd, buffer, sizeof(buffer) - 1, 0, (struct sockaddr *)&info->server_addr, &info->addr_len);
        if (len < 0) {
            perror("Receive failed");
            continue;
        }
        buffer[len] = '\0';
        printf("Server: %s\n", buffer);
        
        if (strcmp(buffer, "exit") == 0) {
            printf("Server exited. Closing client.\n");
            exit(0);
        }
    }
    return NULL;
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    struct server_info info;
    pthread_t recv_thread;
    char message[BUFFER_SIZE];
    
    // Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(1);
    }
    
    
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");  // Server IP
    
    printf("UDP Chat Client started. Type 'bye' to quit.\n");
    
    
    info.sockfd = sockfd;
    info.server_addr = server_addr;
    info.addr_len = sizeof(server_addr);
    
    
    pthread_create(&recv_thread, NULL, receive_messages, &info);
    pthread_detach(recv_thread);
    
    
    while (1) {
        printf("You (Client): ");
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = '\0';
        
        if (sendto(sockfd, message, strlen(message), 0, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("Send failed");
        }
        
        if (strcmp(message, "bye") == 0) {
            printf("Client exiting.\n");
            break;
        }
    }
    
    close(sockfd);
    return 0;
}
