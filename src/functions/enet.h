#ifndef ENET_H
#define ENET_H

#include <enet/enet.h>
#include <string>

void cleanup(ENetHost* client);
void send_packet(char message[], int size, ENetPeer *peer);
void send_packet(std::string message, ENetPeer *peer);
int initialization(ENetHost** client);

#endif // ENET_H
