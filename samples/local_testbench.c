#include "eos_sdk.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

void OnLoginComplete(const EOS_Connect_LoginCallbackInfo* Data) {
    if (Data->ResultCode == EOS_Success) {
        printf("[Testbench] Login successful! UserId: %s\n", (const char*)Data->LocalUserId);
    } else {
        printf("[Testbench] Login failed!\n");
    }
}

int main(int argc, char** argv) {
    // 1. Initialize
    EOS_InitializeOptions initOpts = {1, "SplituxGame", "1.0"};
    EOS_Initialize(&initOpts);

    EOS_Platform_Options platOpts = {1, "Prod1", "Sand1", "Dep1", "Client1", "Secret1"};
    EOS_HPlatform platform = EOS_Platform_Create(&platOpts);

    EOS_HConnect connect = EOS_Platform_GetConnectInterface(platform);
    EOS_HP2P p2p = EOS_Platform_GetP2PInterface(platform);

    // Parse port from args to allow testing two instances
    const char* myUserId = "local_player:7777";
    const char* targetUserId = "local_player:7778";
    
    if (argc > 1) {
        if (strcmp(argv[1], "2") == 0) {
            myUserId = "local_player:7778";
            targetUserId = "local_player:7777";
        }
    }

    printf("--- Running Testbench as %s ---\n", myUserId);

    // 2. Login
    EOS_Connect_LoginOptions loginOpts = {1, (EOS_ProductUserId)myUserId};
    EOS_Connect_Login(connect, &loginOpts, NULL, OnLoginComplete);

    // 3. Tick to process login callback
    printf("--- Ticking Platform ---\n");
    EOS_Platform_Tick(platform);

    // 4. Accept connections
    EOS_P2P_AcceptConnectionOptions acceptOpts = {1, (EOS_ProductUserId)myUserId, (EOS_ProductUserId)targetUserId};
    EOS_P2P_AcceptConnection(p2p, &acceptOpts);

    // 5. Send a packet
    char message[128];
    sprintf(message, "Hello from %s!", myUserId);
    
    EOS_P2P_SendPacketOptions sendOpts = {
        1, 
        (EOS_ProductUserId)myUserId, 
        (EOS_ProductUserId)targetUserId, 
        message, 
        strlen(message) + 1, 
        0
    };
    
    printf("--- Sending Packet to %s ---\n", targetUserId);
    EOS_P2P_SendPacket(p2p, &sendOpts);

    // 6. Loop and receive packets (simulate a few frames)
    for (int i = 0; i < 5; ++i) {
        EOS_Platform_Tick(platform);
        
        char buffer[256];
        uint32_t bytesWritten = 0;
        EOS_ProductUserId remoteId = NULL;

        EOS_P2P_ReceivePacketOptions recvOpts = {
            1, 
            (EOS_ProductUserId)myUserId, 
            sizeof(buffer), 
            (uint8_t*)buffer, 
            &bytesWritten, 
            &remoteId
        };

        if (EOS_P2P_ReceivePacket(p2p, &recvOpts) == EOS_Success) {
            printf("[Testbench] Received Packet from %s: '%s'\n", (const char*)remoteId, buffer);
        }

        usleep(100000); // 100ms
    }

    EOS_Platform_Release(platform);
    return 0;
}
