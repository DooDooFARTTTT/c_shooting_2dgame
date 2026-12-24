import socket
import struct

from dataclasses import dataclass


#nome, posx, posy, spdx, spdy, directiondegree, hpleft
format = '<16sfffffi'
PACKET_SIZE = struct.calcsize(format)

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

    packed = struct.pack(
        format,
        serializedPlayerName,
        player.posX,
        player.posY,
        player.speedX,
        player.speedY,
        player.directDegree,
        player.hp,
    )

    cSocket.sendto(packed, addr)


def receivePlayer(cSocket):
    packet, addr = cSocket.recvfrom(1024)
    if len(packet) != PACKET_SIZE:
        raise ValueError(f"Expected {PACKET_SIZE} packet bytes, got {len(packet)}")

    unpacked = struct.unpack(format, packet)
    try:
        name = unpacked[0].split(b'\x00', 1)[0].decode('utf-8')
    except UnicodeDecodeError as error:
        raise ValueError("Player name is not valid UTF-8") from error

    return playerInfo(name, unpacked[1], unpacked[2], unpacked[3], unpacked[4], unpacked[5], unpacked[6]), addr
        

players = {}  # (ip, port) -> latest player snapshot

with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as server:
    server.bind(("0.0.0.0", 10000))

    while True:
        try:
            playerSnapshot, ipAdd = receivePlayer(server)
        except ValueError as error:
            print(f"Ignoring invalid player packet: {error}")
            continue

        players[ipAdd] = playerSnapshot

        for recipientAddr in players:
            if recipientAddr == ipAdd:
                continue

            sendCPlayer(server, recipientAddr, playerSnapshot)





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