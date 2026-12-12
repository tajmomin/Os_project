#include<stdio.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include <unistd.h>
#include <string.h>
int main(){
    //socket created
int network_socket;
network_socket = socket(AF_INET, SOCK_STREAM, 0);

// Specify an address for the socket
struct sockaddr_in server_address;
server_address.sin_family = AF_INET;
server_address.sin_port = htons(9002);
server_address.sin_addr.s_addr = INADDR_ANY;
int connection_status = connect(network_socket,(struct sockaddr *) &server_address, sizeof(server_address));
sleep(10);
  if(connection_status == -1){
    printf("There was an error\n");
  }

  //Send data to server
  char client_message[] = "Hello from client\n";
  send(network_socket,client_message,strlen(client_message),0);
  //recieve data
char server_response[256];
  recv(network_socket,&server_response,sizeof(server_response), 0 );

  //print data we get back
  printf("The server sent the data: %s\n", server_response); 

  close(network_socket);
return 0;

}