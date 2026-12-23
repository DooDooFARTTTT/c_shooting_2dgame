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

def sendCPlayer(cSocket, addr, playerName, posX, posY, speedX, speedY):
    dati = playerInfo(playerName, posX, posY, speedX, speedY) 

    serializedPlayerName = bytes(dati.name, "utf-8")

    packed = struct.pack(format, serializedPlayerName, dati.posX, dati.posY, dati.speedX, dati.speedY)

    cSocket.sendto(packed, addr)

#"Player:%sspdx:%.4f,spdy:%.4f,posx:%.4f,posy:%.4f"
with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as server:
    server.bind(("0.0.0.0", 10000))

    data, addr = server.recvfrom(1024)
    print(data.decode())

    '''
    while True
        data, addr = server.recvfrom(1024)
        print(data.decode())'''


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

'''
    while True:
        posx += speedx
        posy += speedy

        reply = (
            f"Player:{nomePlayer},"
            f"speedx:{speedx},speedy:{speedy},"
            f"posx:{posx},posy:{posy}"
        )
        server.sendto(reply.encode("utf-8"), addr)
        time.sleep(0.030)'''

