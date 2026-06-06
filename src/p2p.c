#include "internal.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>

// Helper to extract port from pseudo-account ID like "player:7777"
static int GetPortFromUserId(EOS_ProductUserId UserId) {
    const char* str = (const char*)UserId;
    const char* colon = strchr(str, ':');
    if (colon) {
        return atoi(colon + 1);
    }
    return 7777; // Default
}

static void EnsureP2PSocket(EOS_ProductUserId LocalUserId) {
    if (g_State.P2PSocket == 0) {
        g_State.P2PSocket = socket(AF_INET, SOCK_DGRAM, 0);
        
        // Set non-blocking
        int flags = fcntl(g_State.P2PSocket, F_GETFL, 0);
        fcntl(g_State.P2PSocket, F_SETFL, flags | O_NONBLOCK);

        g_State.P2PBoundPort = GetPortFromUserId(LocalUserId);

        struct sockaddr_in addr;
        memset(&addr, 0, sizeof(addr));
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // 127.0.0.1
        addr.sin_port = htons(g_State.P2PBoundPort);

        bind(g_State.P2PSocket, (struct sockaddr*)&addr, sizeof(addr));
        printf("[EOS Emulator] Bound local P2P UDP socket to port %d\n", g_State.P2PBoundPort);
    }
}

EOS_EResult EOS_P2P_AcceptConnection(EOS_HP2P Handle, const EOS_P2P_AcceptConnectionOptions* Options) {
    if (!Handle || !Options) return EOS_InvalidParameters;
    
    EnsureP2PSocket(Options->LocalUserId);
    printf("[EOS Emulator] Accepted P2P connection from %s\n", (const char*)Options->RemoteUserId);
    return EOS_Success;
}

EOS_EResult EOS_P2P_SendPacket(EOS_HP2P Handle, const EOS_P2P_SendPacketOptions* Options) {
    if (!Handle || !Options) return EOS_InvalidParameters;
    
    EnsureP2PSocket(Options->LocalUserId);
    int dest_port = GetPortFromUserId(Options->RemoteUserId);

    struct sockaddr_in dest_addr;
    memset(&dest_addr, 0, sizeof(dest_addr));
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    dest_addr.sin_port = htons(dest_port);

    sendto(g_State.P2PSocket, Options->Data, Options->DataLengthBytes, 0,
           (struct sockaddr*)&dest_addr, sizeof(dest_addr));

    return EOS_Success;
}

EOS_EResult EOS_P2P_ReceivePacket(EOS_HP2P Handle, const EOS_P2P_ReceivePacketOptions* Options) {
    if (!Handle || !Options || g_State.P2PSocket == 0) return EOS_NotFound;

    struct sockaddr_in src_addr;
    socklen_t addr_len = sizeof(src_addr);

    ssize_t received = recvfrom(g_State.P2PSocket, Options->OutData, Options->MaxDataSizeBytes, 0,
                                (struct sockaddr*)&src_addr, &addr_len);

    if (received > 0) {
        if (Options->OutBytesWritten) *Options->OutBytesWritten = (uint32_t)received;
        
        // Mock returning the remote ID based on port
        static char mockRemoteId[64];
        sprintf(mockRemoteId, "peer:%d", ntohs(src_addr.sin_port));
        if (Options->OutRemoteUserId) *Options->OutRemoteUserId = mockRemoteId;
        
        return EOS_Success;
    }

    return EOS_NotFound;
}
