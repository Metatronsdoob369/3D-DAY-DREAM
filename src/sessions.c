#include "internal.h"
#include <stdio.h>

void EOS_Sessions_CreateSession(EOS_HSessions Handle, const EOS_Sessions_CreateSessionOptions* Options, void* ClientData, EOS_Sessions_OnCreateSessionCallback CompletionDelegate) {
    if (!Handle || !Options) return;

    printf("[EOS Emulator] Create Session Requested: %s\n", Options->SessionName);

    QueuedCallback cb = {0};
    cb.Type = CB_TYPE_CREATE_SESSION;
    cb.Delegate = (void*)CompletionDelegate;
    cb.ClientData = ClientData;
    cb.ResultCode = EOS_Success;

    EnqueueCallback(&cb);
}

void EOS_Sessions_StartSession(EOS_HSessions Handle, const EOS_Sessions_StartSessionOptions* Options, void* ClientData, EOS_Sessions_OnStartSessionCallback CompletionDelegate) {
    if (!Handle || !Options) return;

    printf("[EOS Emulator] Start Session Requested: %s\n", Options->SessionName);

    QueuedCallback cb = {0};
    cb.Type = CB_TYPE_START_SESSION;
    cb.Delegate = (void*)CompletionDelegate;
    cb.ClientData = ClientData;
    cb.ResultCode = EOS_Success;

    EnqueueCallback(&cb);
}
