#ifndef ENET_H
#define ENET_H

#include <enet/enet.h>

void cleanup(ENetHost* client);
int keyboard_event();
void send_packet(char message[], int size, ENetPeer *peer);
ENetHost* initialization();

#endif // ENET_H
