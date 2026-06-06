#ifndef SPLITUX_EOS_SDK_H
#define SPLITUX_EOS_SDK_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// ----------------------------------------------------------------------------
// Basic Types and Enums
// ----------------------------------------------------------------------------
typedef enum {
    EOS_Success = 0,
    EOS_NoConnection = 1,
    EOS_InvalidParameters = 2,
    EOS_NotFound = 3,
    EOS_LimitExceeded = 4
} EOS_EResult;

#define EOS_EPICACCOUNTID_MAX_LENGTH 32
#define EOS_PRODUCTUSERID_MAX_LENGTH 32

typedef void* EOS_HPlatform;
typedef void* EOS_HConnect;
typedef void* EOS_HSessions;
typedef void* EOS_HP2P;
typedef void* EOS_ProductUserId; // Internally just a string pointer for the emulator

// ----------------------------------------------------------------------------
// Platform Interface
// ----------------------------------------------------------------------------
typedef struct {
    int32_t ApiVersion;
    const char* ProductName;
    const char* ProductVersion;
} EOS_InitializeOptions;

typedef struct {
    int32_t ApiVersion;
    const char* ProductId;
    const char* SandboxId;
    const char* DeploymentId;
    const char* ClientCredentialsId;
    const char* ClientCredentialsSecret;
} EOS_Platform_Options;

EOS_EResult EOS_Initialize(const EOS_InitializeOptions* Options);
EOS_HPlatform EOS_Platform_Create(const EOS_Platform_Options* Options);
void EOS_Platform_Tick(EOS_HPlatform Handle);
void EOS_Platform_Release(EOS_HPlatform Handle);

EOS_HConnect EOS_Platform_GetConnectInterface(EOS_HPlatform Handle);
EOS_HSessions EOS_Platform_GetSessionsInterface(EOS_HPlatform Handle);
EOS_HP2P EOS_Platform_GetP2PInterface(EOS_HPlatform Handle);

// ----------------------------------------------------------------------------
// Connect Interface
// ----------------------------------------------------------------------------
typedef struct {
    int32_t ApiVersion;
    EOS_ProductUserId LocalUserId;
} EOS_Connect_LoginOptions;

typedef struct {
    EOS_EResult ResultCode;
    void* ClientData;
    EOS_ProductUserId LocalUserId;
} EOS_Connect_LoginCallbackInfo;

typedef void (*EOS_Connect_OnLoginCallback)(const EOS_Connect_LoginCallbackInfo* Data);

void EOS_Connect_Login(EOS_HConnect Handle, const EOS_Connect_LoginOptions* Options, void* ClientData, EOS_Connect_OnLoginCallback CompletionDelegate);

// ----------------------------------------------------------------------------
// Sessions Interface
// ----------------------------------------------------------------------------
typedef struct {
    int32_t ApiVersion;
    const char* SessionName;
    const char* BucketId;
    uint32_t MaxPlayers;
    EOS_ProductUserId LocalUserId;
} EOS_Sessions_CreateSessionOptions;

typedef struct {
    EOS_EResult ResultCode;
    void* ClientData;
} EOS_Sessions_CreateSessionCallbackInfo;

typedef void (*EOS_Sessions_OnCreateSessionCallback)(const EOS_Sessions_CreateSessionCallbackInfo* Data);

void EOS_Sessions_CreateSession(EOS_HSessions Handle, const EOS_Sessions_CreateSessionOptions* Options, void* ClientData, EOS_Sessions_OnCreateSessionCallback CompletionDelegate);

typedef struct {
    int32_t ApiVersion;
    const char* SessionName;
} EOS_Sessions_StartSessionOptions;

typedef struct {
    EOS_EResult ResultCode;
    void* ClientData;
} EOS_Sessions_StartSessionCallbackInfo;

typedef void (*EOS_Sessions_OnStartSessionCallback)(const EOS_Sessions_StartSessionCallbackInfo* Data);

void EOS_Sessions_StartSession(EOS_HSessions Handle, const EOS_Sessions_StartSessionOptions* Options, void* ClientData, EOS_Sessions_OnStartSessionCallback CompletionDelegate);

// ----------------------------------------------------------------------------
// P2P Interface
// ----------------------------------------------------------------------------
typedef struct {
    int32_t ApiVersion;
    EOS_ProductUserId LocalUserId;
    EOS_ProductUserId RemoteUserId;
    const void* Data;
    uint32_t DataLengthBytes;
    uint8_t Reliability; // 0 = Unreliable, 1 = Reliable
} EOS_P2P_SendPacketOptions;

typedef struct {
    int32_t ApiVersion;
    EOS_ProductUserId LocalUserId;
    uint32_t MaxDataSizeBytes;
    uint8_t* OutData;
    uint32_t* OutBytesWritten;
    EOS_ProductUserId* OutRemoteUserId;
} EOS_P2P_ReceivePacketOptions;

typedef struct {
    int32_t ApiVersion;
    EOS_ProductUserId LocalUserId;
    EOS_ProductUserId RemoteUserId;
} EOS_P2P_AcceptConnectionOptions;

EOS_EResult EOS_P2P_SendPacket(EOS_HP2P Handle, const EOS_P2P_SendPacketOptions* Options);
EOS_EResult EOS_P2P_ReceivePacket(EOS_HP2P Handle, const EOS_P2P_ReceivePacketOptions* Options);
EOS_EResult EOS_P2P_AcceptConnection(EOS_HP2P Handle, const EOS_P2P_AcceptConnectionOptions* Options);

#ifdef __cplusplus
}
#endif

#endif // SPLITUX_EOS_SDK_H
