import socket
import time
import struct

from dataclasses import dataclass


#nome, posx, posy, spdx, spdy, directiondegree, hpleft
format = '16sfffffi'

@dataclass
class playerInfo:
    name: str
    posX: float
    posY: float
    speedX: float
    speedY: float
    directDegree: float
    hp: int

def sendCPlayer(cSocket, addr, player):

    serializedPlayerName = bytes(player.name, "utf-8")

    packed = struct.pack(format, serializedPlayerName, player.posX, player.posY, player.speedX, player.speedY)

    cSocket.sendto(packed, addr)


def receivePlayer(cSocket):
    packet, addr = cSocket.recvfrom(1024)

    unpacked = struct.unpack(format, packet)
    return playerInfo(unpacked[0].strip(b'\x00').decode('utf-8'), unpacked[1], unpacked[2], unpacked[3], unpacked[4], unpacked[5], unpacked[6]), addr





with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as server:
    server.bind(("0.0.0.0", 10000))

    data, addr = server.recvfrom(1024)
    print(data.decode())


    
    while True:
        receivePlayer(server)
        

players = {} #(ip) -> player
knownIp = ["127.0.0.1"]

with socker.socket(socket.AF_INET, socket.SOCK_DGRAM) as server:
    server.bind(("0.0.0.0", 10000))

    while True:
        playerSnapshot, ipAdd = receivePlayer(server)

        if addr not in knownIp:
            knownIp.append(addr)

        players[ipAdd] = playerSnapshot

        for addr in knownIp:
            if addr == ipAdd:
                continue

            sendCPlayer(server, addr, players[addr])





'''   
#"Player:%sspdx:%.4f,spdy:%.4f,posx:%.4f,posy:%.4f"
with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as server:
    server.bind(("0.0.0.0", 10000))

    data, addr = server.recvfrom(1024)
    print(data.decode())

    
    while True
        data, addr = server.recvfrom(1024)
        print(data.decode())


    nomePlayer = "lore"
    speedx = 1
    speedy = 1
    posx = 10
    posy = 10

    while True:
        posy += speedy
        posx += speedx

        sendCPlayer(server, addr, nomePlayer, posx, posy, speedx, speedy)
        time.sleep(0.030)


    while True:
        posx += speedx
        posy += speedy

        reply = (
            f"Player:{nomePlayer},"
            f"speedx:{speedx},speedy:{speedy},"
            f"posx:{posx},posy:{posy}"
        )
        server.sendto(reply.encode("utf-8"), addr)
        time.sleep(0.030)

'''