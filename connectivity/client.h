#pragma once

#include <stdio.h>
#include <string.h>

#include "playerSnapshot.h"

#define PORT 10000
#define BUF_SIZE 1024
#define IP_LOOPBACK "127.0.0.1"

typedef struct ClientConn ClientConn;

void enstablishConnection(ClientConn* conn, char* clientIp, char* serverIp);
ClientConn *createClientConn();
void sendJetInfo(ClientConn *conn, PlayerSnapshot* player);
PlayerSnapshot receiveJetInfo(ClientConn *conn);
