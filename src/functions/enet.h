#ifndef ENET_H
#define ENET_H

#include <enet/enet.h>
#include <string>

int initialization(ENetHost** client);
void cleanup(ENetHost* client);
void send_packet(char message[], int size, ENetPeer *peer);
void send_packet(std::string message, ENetPeer *peer);
void stripPacketNL(const char* packetData, int lenght, int &n);

#endif // ENET_H
