#ifndef SPLITUX_EOS_INTERNAL_H
#define SPLITUX_EOS_INTERNAL_H

#include "eos_sdk.h"

#define MAX_CALLBACKS 32

typedef enum {
    CB_TYPE_LOGIN,
    CB_TYPE_CREATE_SESSION,
    CB_TYPE_START_SESSION
} CallbackType;

typedef struct {
    CallbackType Type;
    void* Delegate;
    void* ClientData;
    EOS_EResult ResultCode;
    EOS_ProductUserId UserId; // For login
} QueuedCallback;

typedef struct {
    int Initialized;
    
    // Callback Queue (Deterministic execution on Tick)
    QueuedCallback CallbackQueue[MAX_CALLBACKS];
    int CallbackCount;

    // UDP Socket for P2P
    int P2PSocket;
    int P2PBoundPort;

} PlatformState;

extern PlatformState g_State;

void EnqueueCallback(const QueuedCallback* cb);

#endif // SPLITUX_EOS_INTERNAL_H
