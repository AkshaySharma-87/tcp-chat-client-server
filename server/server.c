# include <winsock2.h>
#include<windows.h>
# include<stdio.h>

int main(void) {
    printf("Server is starting...\n");
    WSADATA wsa; 
   int result = WSAStartup(MAKEWORD(2,2),&wsa);
if (result != 0) {
    printf("Winsock failed\n");
    return 1;
}
else{
    printf("Winsock initialized\n");
}

SOCKET server_socket=socket(AF_INET,SOCK_STREAM,0);
if(server_socket){
    printf("Socket formed\n");
}
else{
    printf("Socket not formed\n");
    return 1;
}
struct sockaddr_in server_addr;
server_addr.sin_addr.s_addr=INADDR_ANY;
server_addr.sin_family=AF_INET;
server_addr.sin_port=htons(8080);
// Perform the bind
int bind_result = bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr));

// Check the condition
if (bind_result == SOCKET_ERROR) {
    printf("Bind failed! Error code: %d\n", WSAGetLastError());
    closesocket(server_socket);
    WSACleanup();
    return 1; 
} else {
    printf("Bind successful! Port 8080 is now reserved for this app.\n");
}
    return 0;
}
