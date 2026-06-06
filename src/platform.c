#include "internal.h"
#include <stdio.h>
#include <string.h>

PlatformState g_State = {0};

void EnqueueCallback(const QueuedCallback* cb) {
    if (g_State.CallbackCount < MAX_CALLBACKS) {
        g_State.CallbackQueue[g_State.CallbackCount++] = *cb;
    }
}

EOS_EResult EOS_Initialize(const EOS_InitializeOptions* Options) {
    if (!Options) return EOS_InvalidParameters;
    printf("[EOS Emulator] Initialize called (Version %d)\n", Options->ApiVersion);
    g_State.Initialized = 1;
    g_State.CallbackCount = 0;
    return EOS_Success;
}

EOS_HPlatform EOS_Platform_Create(const EOS_Platform_Options* Options) {
    if (!g_State.Initialized || !Options) return NULL;
    printf("[EOS Emulator] Platform Create (Product: %s)\n", Options->ProductId);
    // Return a dummy pointer
    return (EOS_HPlatform)0xDEADBEEF;
}

void EOS_Platform_Tick(EOS_HPlatform Handle) {
    if (!Handle) return;

    // Process all queued callbacks deterministically
    for (int i = 0; i < g_State.CallbackCount; ++i) {
        QueuedCallback* cb = &g_State.CallbackQueue[i];
        
        switch (cb->Type) {
            case CB_TYPE_LOGIN: {
                EOS_Connect_OnLoginCallback delegate = (EOS_Connect_OnLoginCallback)cb->Delegate;
                EOS_Connect_LoginCallbackInfo info;
                info.ResultCode = cb->ResultCode;
                info.ClientData = cb->ClientData;
                info.LocalUserId = cb->UserId;
                if (delegate) delegate(&info);
                break;
            }
            case CB_TYPE_CREATE_SESSION: {
                EOS_Sessions_OnCreateSessionCallback delegate = (EOS_Sessions_OnCreateSessionCallback)cb->Delegate;
                EOS_Sessions_CreateSessionCallbackInfo info;
                info.ResultCode = cb->ResultCode;
                info.ClientData = cb->ClientData;
                if (delegate) delegate(&info);
                break;
            }
            case CB_TYPE_START_SESSION: {
                EOS_Sessions_OnStartSessionCallback delegate = (EOS_Sessions_OnStartSessionCallback)cb->Delegate;
                EOS_Sessions_StartSessionCallbackInfo info;
                info.ResultCode = cb->ResultCode;
                info.ClientData = cb->ClientData;
                if (delegate) delegate(&info);
                break;
            }
        }
    }
    // Clear the queue after processing
    g_State.CallbackCount = 0;
}

void EOS_Platform_Release(EOS_HPlatform Handle) {
    if (Handle) {
        printf("[EOS Emulator] Platform Released\n");
        g_State.Initialized = 0;
    }
}

EOS_HConnect EOS_Platform_GetConnectInterface(EOS_HPlatform Handle) {
    return Handle ? (EOS_HConnect)0x1111 : NULL;
}

EOS_HSessions EOS_Platform_GetSessionsInterface(EOS_HPlatform Handle) {
    return Handle ? (EOS_HSessions)0x2222 : NULL;
}

EOS_HP2P EOS_Platform_GetP2PInterface(EOS_HPlatform Handle) {
    return Handle ? (EOS_HP2P)0x3333 : NULL;
}
