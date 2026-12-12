#include<stdio.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include <unistd.h>
#include<pthread.h>
char server_message[256] = "You have reached the server\n";
void *Handle_client(void* arg){
        int client_socket = *(int *)arg;
    free(arg);
  char client_message[256];
 int bytes_received = recv(client_socket, client_message,sizeof(client_message) - 1, 0);
 if (bytes_received > 0) {
client_message[bytes_received] = '\0';
printf("Client sent: %s\n", client_message);
        }                         
send(client_socket,server_message,sizeof(server_message),0);
close(client_socket);
    return NULL;
}
int main(){

    
    int server_socket;
    server_socket = socket(AF_INET, SOCK_STREAM, 0);


    struct sockaddr_in server_address = {0};
server_address.sin_family = AF_INET;
server_address.sin_port = htons(9002);
server_address.sin_addr.s_addr = INADDR_ANY;

bind(server_socket, (struct sockaddr*) &server_address, sizeof(server_address));
listen(server_socket, 5 );


 while(1){
    int client_socket;
    client_socket = accept(server_socket,NULL,NULL);
    if (client_socket == -1) {
    perror("accept");
    continue;
}
pthread_t thread;

int *client_ptr = malloc(sizeof(int));
*client_ptr = client_socket;

pthread_create(&thread, NULL, Handle_client, client_ptr);

pthread_detach(thread);
 
 }
 close(server_socket);
    return 0;

}