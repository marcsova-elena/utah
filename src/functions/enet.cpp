#include "enet.h"

#include <stdio.h>
#include <sys/select.h>

int initialization(ENetHost** client)	/* Initializace klienta */
{
    if(enet_initialize() != 0)
    {
        printf("An error occurred while initializing ENet\n");
        return EXIT_FAILURE;
    }

    std::atexit(enet_deinitialize); //otestovat potom se serverem, jestli nedela potize
    *client = enet_host_create(NULL,	/* vytvoří host klienta */
                               1,	/* dovoli jen jednu outgoing connection */
                               2,	/* povoli az dva kanaly, 0 a 1 */
                               0		/* ocekava jakykoliv mnozstvi prichoziho bandwidthu */,
                               0		/* ocekava jakykoliv mnozstvi odchoziho bandwidthu */);
    //Kdyby byl problem s klientem, vypise chybovou radku
    if(*client == NULL)
    {
        printf("An error occurred while trying to create an ENet client host\n");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
void cleanup(ENetHost* client)
{
	enet_host_flush(client);
	enet_host_destroy(client);
	atexit (enet_deinitialize);
}
void send_packet(char message[], int size, ENetPeer *peer)	/* Posilani packetu */
{
	ENetPacket *packet = enet_packet_create (message,
											  size,
											  ENET_PACKET_FLAG_RELIABLE);
	enet_peer_send(peer, 0, packet);	/* Send the packet to the peer over channel id 0. */
}
void send_packet(std::string message, ENetPeer *peer)	/* Posilani packetu */
{
	ENetPacket *packet = enet_packet_create (message.c_str(),
											  message.size(),
											  ENET_PACKET_FLAG_RELIABLE);
	enet_peer_send(peer, 0, packet);	/* Send the packet to the peer over channel id 0. */
}
void stripPacketNL(const char* packetData, int lenght, int &n)	//strips packet until new line	//todo: check if works correctly and changes the packet
{
    while(packetData[n] != '\n' && n < lenght)  //checks if it isn't stuck in an infinite loop
        n++;
    n++;
}
