#include <stdio.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <ws2spi.h>

#pragma comment(lib, "ws2_32.lib")

int scanPort(const char *ip, int port){
    SOCKET sock;
    struct sockaddr_in addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if(sock == INVALID_SOCKET) return -1;

    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);

    addr.sin_addr.s_addr = inet_addr(ip);

    int result = connect(sock,(struct sockaddr*)&addr, sizeof(addr));

    closesocket(sock);

    if (result == 0)
        return 1;
    else 
        return 0;    
}


int main(){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);


    char ip[32];
    int start, end;

    printf("IP alvo: ");
    scanf("%31s",ip);

    printf("Porta Inicial: ");
    scanf("%d", &start);

    printf("Porta Final: ");
    scanf("%d", &end);

    printf("\n--- Portas abertas em %s --- \n");

    for(int port = start; port <= end; port++)
    {
        if(scanPort(ip,port))
        {
            printf("Porta %d: Aberta\n", port);
        }
    }
    printf("\n Scan finalizado.\n");

    WSACleanup();

    return 0;


}