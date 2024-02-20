#ifndef ENET_H
#define ENET_H

#include <enet/enet.h>

void cleanup(ENetHost* client);
void send_packet(char message[], int size, ENetPeer *peer);
int initialization(ENetHost** client);

#endif // ENET_H
