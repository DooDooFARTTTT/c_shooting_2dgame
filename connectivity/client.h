#pragma once

#include <stdio.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include<windows.h>

#include "raylib.h"
#include "../player/player.h"

#define PORT 10000
#define BUF_SIZE 1024
#define IP_LOOPBACK "127.0.0.1"



typedef struct ClientConn{
    WSADATA wsa;
    SOCKET sock; 
    struct sockaddr_in server_addr;
    char buffer[BUF_SIZE];
}ClientConn;

ClientConn enstablishConnection();