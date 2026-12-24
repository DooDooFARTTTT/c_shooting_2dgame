#include "client.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <stdlib.h>

typedef struct ClientConn{
    WSADATA wsa;
    SOCKET sock; 
    struct sockaddr_in server_addr;
    char buffer[BUF_SIZE];
}ClientConn;

ClientConn* createClientConn(){
    ClientConn *newConn = malloc(sizeof(ClientConn));
    if(newConn == NULL){
        printf("Unable to allocate client connection\n");
        return NULL;
    }

    if(WSAStartup(MAKEWORD(2, 2), &newConn->wsa) != 0){
        printf("errore wsastartup\n");
        free(newConn);
        return NULL;
    }

    newConn->sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    if(newConn->sock == INVALID_SOCKET){
        printf("errore socket: %d\n", WSAGetLastError());
        WSACleanup();
        free(newConn);
        return NULL;
    }

    u_long nonblocking = 1;
    if(ioctlsocket(newConn->sock, FIONBIO, &nonblocking) == SOCKET_ERROR){
        printf("ioctlsocket failed: %d\n", WSAGetLastError());
        closesocket(newConn->sock);
        WSACleanup();
        free(newConn);
        return NULL;
    }

    memset(&newConn->server_addr, 0, sizeof(newConn->server_addr));
    newConn->server_addr.sin_family = AF_INET;
    newConn->server_addr.sin_port = htons(PORT);

    return newConn;
}

void enstablishConnection(ClientConn* conn, char* serverIp){

    //assegno l'ip confertito con inet_pton e verifico se è valido
    if(inet_pton(AF_INET, serverIp, &conn->server_addr.sin_addr) != 1){
        printf("ip invalido\n");
        closesocket(conn->sock);
        WSACleanup();
    }
}

void sendJetInfo(ClientConn *conn, PlayerSnapshot* player){
    //creo il buffer con tutti i dati da inviari
    memset(conn->buffer, 0, 40);
    memcpy(conn->buffer, player->name, 16);
    memcpy(conn->buffer + 16, &player->posX, 4);
    memcpy(conn->buffer + 20, &player->posY, 4);
    memcpy(conn->buffer + 24, &player->speedX, 4);
    memcpy(conn->buffer + 28, &player->speedY, 4);
    memcpy(conn->buffer + 32, &player->directionDegree, 4);
    memcpy(conn->buffer + 36, &player->hp, 4);

    //invio i dati
    int sent = sendto(conn->sock, conn->buffer, 40, 0, (struct sockaddr *)&conn->server_addr, sizeof(conn->server_addr));

    //verifica dell'errore
    if(sent == SOCKET_ERROR){
        printf("Errore sendto(): %d\n", WSAGetLastError());
        closesocket(conn->sock);
        WSACleanup();
    }
}

int receiveJetInfo(ClientConn *conn, PlayerSnapshot *player){
    memset(conn->buffer, 0, 40);

    //ricevo i dati
    int received = recvfrom(conn->sock, conn->buffer, 40, 0, NULL, NULL);

    if(received == SOCKET_ERROR){
        int error = WSAGetLastError();
        if(error != WSAEWOULDBLOCK){
            printf("recvfrom failed: %d\n", error);
        }
        return 0;
        
    }else if(received != 40){
        printf("Unexpected player packet size: %d bytes\n", received);
        return 0;
    }

    //copio i dati nel player
    memset(player, 0, sizeof(*player));
    memcpy(player->name, conn->buffer, 16);
    memcpy(&player->posX, conn->buffer + 16, 4);
    memcpy(&player->posY, conn->buffer + 20, 4);
    memcpy(&player->speedX, conn->buffer + 24, 4);
    memcpy(&player->speedY, conn->buffer + 28, 4);
    memcpy(&player->directionDegree, conn->buffer + 32, 4);
    memcpy(&player->hp, conn->buffer + 36, 4);
    return 1;
}


/*ESSENZIALMENTE LA BIBBIA DA TENERE
//assegno l'ip confertito con inet_pton e verifico se è valido
int main(void){
    WSADATA wsa;

    //attiva winsock
    if(WSAStartup(MAKEWORD(2, 2), &wsa) != 0){
        printf("errore wsastartup\n");
        return 1;
    }

    //creo il socket ipv4,e gli dico di usare datagrammi (tipico di udp) ,di tipo udp
    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    if(sock == INVALID_SOCKET){
        printf("errore socket: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    //creo la structo per il server address, e la popolo con il tipo di connessione e assegno la porta con htons
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    //assegno l'ip confertito con inet_pton e verifico se è valido
    if(inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) != 1){
        printf("ip invalido\n");
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    const char *msg = "ORCODIO DA C!";  //messaggio da inviare

    //invio del messaggio pasando il socket, il messaggio, la lunghezza
    //la flag (0), il sock_address in pratica il server, dimensione del server
    int sent = sendto(sock, msg, (int)strlen(msg), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));

    //verifica dell'errore
    if(sent == SOCKET_ERROR){
        printf("Errore sendto(): %d\n", WSAGetLastError());
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    Player player1 = {0};
    player1.speed.x++;
    player1.speed.y++;
    strcpy(player1.name, "Lore");
    Player player2 = {0};
    player2.speed.x += 2;
    player2.speed.y += 2;
    strcpy(player2.name, "Andi");

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "raylib [core] example - basic window");
    SetTargetFPS(FPS);

    while(!WindowShouldClose()){
        

    /*
    while(1){
        char info[128];
        player1.position.x += player1.speed.x;
        player1.position.y += player1.speed.y;
        player2.position.x += player2.speed.x;
        player2.position.y += player2.speed.y;

        
        snprintf(info, sizeof(info), "Player:%sspdx:%.4f,spdy:%.4f,posx:%.4f,posy:%.4f",player1.name, player1.speed.x, player1.speed.y, player1.position.x, player1.position.y); 
        

        int sent = sendto(sock, info, (int)strlen(info), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));

        //verifica dell'errore
        if(sent == SOCKET_ERROR){
            printf("Errore sendto(): %d\n", WSAGetLastError());
            closesocket(sock);
            WSACleanup();
            return 1;
        }

        snprintf(info, sizeof(info), "Player:%sspdx:%.4f,spdy:%.4f,posx:%.4f,posy:%.4f",player2.name, player2.speed.x, player2.speed.y, player2.position.x, player2.position.y); 

        sent = sendto(sock, info, (int)strlen(info), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));

        //verifica dell'errore
        if(sent == SOCKET_ERROR){
            printf("Errore sendto(): %d\n", WSAGetLastError());
            closesocket(sock);
            WSACleanup();
            return 1;
        }

        if(player1.speed.x >= 200){
            break;
        }

        Sleep(30);
    }

    while(1){
        BeginDrawing(); 
        ClearBackground(BLACK);
        char buffer[BUF_SIZE] = {0};
        int received = recvfrom(sock, buffer, sizeof(buffer) - 1, 0, NULL, NULL);

        if(received == SOCKET_ERROR){
            printf("recvfrom failed: %d\n", WSAGetLastError());
        }else {
            buffer[received] = '\0';
            Player p = {0};
            memcpy(p.name, buffer, 16);
            memcpy(&p.position.x, buffer + 16, 4);
            memcpy(&p.position.y, buffer + 20, 4);
            memcpy(&p.speed.x, buffer + 24, 4);
            memcpy(&p.speed.y, buffer + 28, 4);
            printf("Python replied: %s - %0.2f - %0.2f - %0.2f - %0.2f\n", p.name, p.position.x, p.position.y, p.speed.x, p.speed.y);
            DrawCircle(p.position.x, p.position.y, 5, RED);
        } 
        EndDrawing();       
    }
    
    
        //----------------------------------------------------------------------------------
    }
    

    CloseWindow();
}
*/