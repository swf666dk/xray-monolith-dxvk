// Offline/Linux stub for the DirectPlay-based networking layer.
// Single-player does not use client/server networking; these definitions keep
// the game classes linkable without DirectPlay.
#include "stdafx.h"
#include "NET_Client.h"
#include "NET_Server.h"
#include "NET_Common.h"

XRNETSERVER_API ClientID BroadcastCID(0xffffffff);
XRNETSERVER_API Flags32 psNET_Flags = {0};
XRNETSERVER_API int psNET_ClientUpdate = 30;
XRNETSERVER_API int psNET_ClientPending = 2;
XRNETSERVER_API char psNET_Name[32] = "Player";
XRNETSERVER_API BOOL psNET_direct_connect = FALSE;
XRNETSERVER_API int psNET_ServerUpdate = 30;
XRNETSERVER_API int psNET_ServerPending = 3;

int get_psNET_ClientUpdate()
{
    return psNET_ClientUpdate;
}
int get_psNET_ServerUpdate()
{
    return psNET_ServerUpdate;
}

void ip_address::set(LPCSTR src_string)
{
    unsigned b[4] = {};
    if (sscanf(src_string, "%u.%u.%u.%u", &b[0], &b[1], &b[2], &b[3]) == 4)
    {
        m_data.a1 = (u8)b[0];
        m_data.a2 = (u8)b[1];
        m_data.a3 = (u8)b[2];
        m_data.a4 = (u8)b[3];
    }
    else
        m_data.data = 0;
}

xr_string ip_address::to_string() const
{
    string128 res;
    xr_sprintf(res, sizeof(res), "%u.%u.%u.%u", m_data.a1, m_data.a2, m_data.a3, m_data.a4);
    return xr_string(res);
}

void IClientStatistic::Update(DPN_CONNECTION_INFO& CI)
{
    ci_last = CI;
}

INetQueue::INetQueue()
{
    unused.reserve(16);
    for (int i = 0; i < 16; ++i)
        unused.push_back(xr_new<NET_Packet>());
}
INetQueue::~INetQueue()
{
    for (NET_Packet* p : ready)
        xr_delete(p);
    for (NET_Packet* p : unused)
        xr_delete(p);
    ready.clear();
    unused.clear();
}
NET_Packet* INetQueue::Create()
{
    NET_Packet* p = unused.empty() ? xr_new<NET_Packet>() : unused.back();
    if (!unused.empty())
        unused.pop_back();
    ready.push_back(p);
    return p;
}
NET_Packet* INetQueue::Create(const NET_Packet& _other)
{
    NET_Packet* p = Create();
    *p = _other;
    return p;
}
NET_Packet* INetQueue::Retreive()
{
    if (ready.empty())
        return nullptr;
    return ready.front();
}
void INetQueue::Release()
{
    if (ready.empty())
        return;
    NET_Packet* p = ready.front();
    ready.pop_front();
    p->B.count = 0;
    p->r_pos = 0;
    unused.push_back(p);
}

IClient::IClient(CTimer* timer)
    : stats(timer), server(nullptr)
{
    ID.set(0xffffffff);
    m_cAddress.m_data.data = 0;
    m_guid[0] = 0;
    m_guid[1] = 0;
    dwTime_LastUpdate = 0;
    m_dwPort = 0;
    process_id = 0;
    flags.bLocal = FALSE;
    flags.bConnected = FALSE;
    flags.bReconnect = FALSE;
    flags.bVerified = TRUE;
}

IClient::~IClient()
{
}

void IClient::_SendTo_LL(const void*, u32, u32, u32)
{
}

IPureClient::IPureClient(CTimer* tm)
    : device_timer(tm), net_Connected(EnmConnectionFails), net_Syncronised(FALSE),
      net_Disconnected(FALSE), net_Statistic(tm), net_Time_LastUpdate(0),
      net_TimeDelta(0), net_TimeDelta_Calculated(0), net_TimeDelta_User(0),
      net_ClientID(0xffffffff)
{
    NET = nullptr;
    net_Address_device = nullptr;
    net_Address_server = nullptr;
}

IPureClient::~IPureClient()
{
    if (psNET_direct_connect)
        psNET_direct_connect = FALSE;
}

BOOL IPureClient::Connect(LPCSTR options)
{
    if (!options)
        return FALSE;
    if (!psNET_direct_connect)
        return FALSE; // DirectPlay multiplayer is not implemented on Linux.
    net_Disconnected = FALSE;
    net_Connected = EnmConnectionCompleted;
    net_Syncronised = TRUE;
    net_ClientID.set(1);
    net_Time_LastUpdate = 0;
    net_TimeDelta = 0;
    net_TimeDelta_Calculated = 0;
    return TRUE;
}

void IPureClient::Disconnect()
{
    net_Connected = EnmConnectionWait;
    net_Syncronised = FALSE;
    net_Disconnected = TRUE;
}
void IPureClient::net_Syncronize()
{
    net_Syncronised = TRUE;
}
void IPureClient::Send(NET_Packet&, u32, u32)
{
}
void IPureClient::Flush_Send_Buffer()
{
}
void IPureClient::OnMessage(void* data, u32 size)
{
    if (!data || !size || !psNET_direct_connect)
        return;
    net_Queue.Lock();
    NET_Packet* P = net_Queue.Create();
    P->construct(data, size);
    P->timeReceive = timeServer_Async();
    net_Queue.Unlock();
}
BOOL IPureClient::net_HasBandwidth()
{
    return psNET_direct_connect ? TRUE : FALSE;
}
void IPureClient::ClearStatistic()
{
    net_Statistic.Clear();
}
void IPureClient::UpdateStatistic()
{
}
bool IPureClient::GetServerAddress(ip_address&, DWORD*)
{
    return false;
}
BOOL IPureClient::net_IsSyncronised()
{
    return net_Syncronised;
}
void IPureClient::_Recieve(const void* data, u32 size, u32)
{
    OnMessage(const_cast<void*>(data), size);
}
void IPureClient::_SendTo_LL(const void*, u32, u32, u32)
{
}
void IPureClient::SendTo_LL(void*, u32, u32, u32)
{
}
HRESULT IPureClient::net_Handler(u32, PVOID)
{
    return 0;
}

IPureServer::IPureServer(CTimer* timer, BOOL Dedicated)
    : connect_options(""), NET(nullptr), net_Address_device(nullptr),
      SV_Client(nullptr), psNET_Port(0), device_timer(timer), m_bDedicated(Dedicated),
      stats()
{
    stats.clear();
    stats.dwSendTime = 0;
}
IPureServer::~IPureServer()
{
    psNET_direct_connect = FALSE;
}
IPureServer::EConnect IPureServer::Connect(LPCSTR options, GameDescriptionData&)
{
    connect_options = options ? options : "";
    psNET_direct_connect = (options && strstr(options, "/single") != nullptr);
    if (!psNET_direct_connect)
    {
        Msg("! Network multiplayer is not implemented in the Linux port (DirectPlay removed)");
        return ErrConnect;
    }
    psNET_Port = 0;
    return ErrNoError;
}
void IPureServer::Disconnect()
{
}
void IPureServer::SendTo_LL(ClientID, void*, u32, u32, u32)
{
}
void IPureServer::SendTo_Buf(ClientID, void*, u32, u32, u32)
{
}
void IPureServer::Flush_Clients_Buffers()
{
}
void IPureServer::SendTo(ClientID ID, NET_Packet& P, u32 dwFlags, u32 dwTimeout)
{
    SendTo_LL(ID, P.B.data, P.B.count, dwFlags, dwTimeout);
}
void IPureServer::SendBroadcast(ClientID, NET_Packet&, u32)
{
}
void IPureServer::SendBroadcast_LL(ClientID, void*, u32, u32)
{
}
void IPureServer::ClearStatistic()
{
    stats.clear();
}
void IPureServer::UpdateClientStatistic(IClient*)
{
}
u32 IPureServer::OnMessage(NET_Packet&, ClientID)
{
    return 0;
}
void IPureServer::OnCL_Connected(IClient*)
{
}
void IPureServer::OnCL_Disconnected(IClient*)
{
}
bool IPureServer::DisconnectClient(IClient*, LPCSTR)
{
    return false;
}
bool IPureServer::DisconnectAddress(const ip_address&, LPCSTR)
{
    return false;
}
void IPureServer::BanClient(IClient*, u32)
{
}
void IPureServer::BanAddress(const ip_address&, u32)
{
}
void IPureServer::UnBanAddress(const ip_address&)
{
}
void IPureServer::Print_Banned_Addreses()
{
}
void IPureServer::UpdateBannedList()
{
}
BOOL IPureServer::HasBandwidth(IClient* C)
{
    if (psNET_direct_connect)
    {
        if (C)
            C->dwTime_LastUpdate = TimeGlobal(device_timer);
        return TRUE;
    }
    return FALSE;
}
bool IPureServer::GetClientAddress(ClientID, ip_address& Address, DWORD* Port)
{
    Address.set("127.0.0.1");
    if (Port)
        *Port = 0;
    return psNET_direct_connect;
}
IClient* IPureServer::ID_to_client(ClientID ID, bool ScanAll)
{
    if (ID.value() == 0)
        return nullptr;
    IClient* client = GetClientByID(ID);
    (void)ScanAll;
    return client;
}
void IPureServer::_Recieve(const void*, u32, u32)
{
}
HRESULT IPureServer::net_Handler(u32, PVOID)
{
    return 0;
}
