#include "internal.h"
#include <stdio.h>

void EOS_Connect_Login(EOS_HConnect Handle, const EOS_Connect_LoginOptions* Options, void* ClientData, EOS_Connect_OnLoginCallback CompletionDelegate) {
    if (!Handle || !Options) return;

    printf("[EOS Emulator] Connect Login Requested (LocalUser: %s)\n", (const char*)Options->LocalUserId);

    // Mock a successful login by queuing the callback
    QueuedCallback cb = {0};
    cb.Type = CB_TYPE_LOGIN;
    cb.Delegate = (void*)CompletionDelegate;
    cb.ClientData = ClientData;
    cb.ResultCode = EOS_Success;
    cb.UserId = Options->LocalUserId; // Echo back the requested ID

    EnqueueCallback(&cb);
}
