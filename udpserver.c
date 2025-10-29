#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8810
#define BUFFER_SIZE 1024

struct client_info {
    int sockfd;
    struct sockaddr_in client_addr;
    socklen_t addr_len;
};

void *receive_messages(void *arg) {
    struct client_info *info = (struct client_info *)arg;
    char buffer[BUFFER_SIZE];
    int len;
    
    while (1) {
        len = recvfrom(info->sockfd, buffer, sizeof(buffer) - 1, 0, (struct sockaddr *)&info->client_addr, &info->addr_len);
        if (len < 0) {
            perror("Receive failed");
            continue;
        }
        buffer[len] = '\0';
        printf("Client: %s\n", buffer);
        
        if (strcmp(buffer, "bye") == 0) {
            printf("Client exited. Closing server.\n");
            exit(0);
        }
    }
    return NULL;
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    struct client_info info;
    pthread_t recv_thread;
    char message[BUFFER_SIZE];
    
    
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(1);
    }
    
    
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(sockfd);
        exit(1);
    }
    
    printf("UDP Chat Server started on port %d. Type 'bye' to quit.\n", PORT);
    
    
    info.sockfd = sockfd;
    info.addr_len = sizeof(info.client_addr);
    
    
    pthread_create(&recv_thread, NULL, receive_messages, &info);
    pthread_detach(recv_thread);
    
    
    while (1) {
        printf("You (Server): ");
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = '\0';
        
        if (sendto(sockfd, message, strlen(message), 0, (struct sockaddr *)&info.client_addr, info.addr_len) < 0) {
            perror("Send failed");
        }
        
        if (strcmp(message, "bye") == 0) {
            printf("Server exiting.\n");
            break;
        }
    }
    
    close(sockfd);
    return 0;
}
