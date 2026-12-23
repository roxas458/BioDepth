#pragma once
#include <enet/enet.h>
#include <cstdint>
#include <vector>
#include <string>
namespace Net {
constexpr uint16_t Port=27020;
constexpr uint8_t Version=2;
enum class Kind:uint8_t { Hello=1, Input=2, Snapshot=3 };
struct Input {uint32_t sequence=0;uint16_t buttons=0;int16_t yaw=0,pitch=0;};
inline void Put16(std::vector<uint8_t>& b,uint16_t v){b.push_back(v&255);b.push_back(v>>8);}
inline void Put32(std::vector<uint8_t>& b,uint32_t v){Put16(b,v&65535);Put16(b,v>>16);}
inline uint16_t Get16(const uint8_t* b){return uint16_t(b[0])|(uint16_t(b[1])<<8);}
inline uint32_t Get32(const uint8_t* b){return uint32_t(Get16(b))|(uint32_t(Get16(b+2))<<16);}
inline std::vector<uint8_t> Encode(Input i){std::vector<uint8_t>b{Version,uint8_t(Kind::Input)};Put32(b,i.sequence);Put16(b,i.buttons);Put16(b,uint16_t(i.yaw));Put16(b,uint16_t(i.pitch));return b;}
inline bool Decode(const uint8_t* b,size_t n,Input& i){if(n!=12||b[0]!=Version||b[1]!=uint8_t(Kind::Input))return false;i={Get32(b+2),Get16(b+6),int16_t(Get16(b+8)),int16_t(Get16(b+10))};return (i.buttons&0xf000)==0;}
class Session {
 ENetHost* host=nullptr;ENetPeer* peer=nullptr;bool initialized=false,server=false,connected=false;
public:
 Session(){initialized=enet_initialize()==0;}
 ~Session(){Close();if(initialized)enet_deinitialize();}
 Session(const Session&)=delete;Session& operator=(const Session&)=delete;
 bool Host(){Close();if(!initialized)return false;ENetAddress a{};a.host=ENET_HOST_ANY;a.port=Port;host=enet_host_create(&a,1,2,0,0);server=host!=nullptr;return server;}
 bool Join(const std::string& ip){Close();if(!initialized)return false;ENetAddress a{};a.port=Port;if(enet_address_set_host_ip(&a,ip.c_str())!=0)return false;host=enet_host_create(nullptr,1,2,0,0);if(!host)return false;peer=enet_host_connect(host,&a,2,Version);if(!peer){Close();return false;}return true;}
 uint32_t Ping()const{return connected&&peer?peer->roundTripTime:0;}
 bool Connected()const{return connected;}
 bool Hosting()const{return server;}
 bool Active()const{return host!=nullptr;}
 void Close(){if(host){if(peer)enet_peer_disconnect_now(peer,0);enet_host_destroy(host);}host=nullptr;peer=nullptr;connected=false;server=false;}
 bool Send(const std::vector<uint8_t>& bytes,bool reliable=false){if(!connected||!peer||bytes.empty()||bytes.size()>65536)return false;auto* p=enet_packet_create(bytes.data(),bytes.size(),reliable?ENET_PACKET_FLAG_RELIABLE:0);if(!p)return false;if(enet_peer_send(peer,reliable?0:1,p)!=0){enet_packet_destroy(p);return false;}return true;}
 template<class Receiver>void Poll(Receiver receive){if(!host)return;ENetEvent e{};for(int budget=0;budget<128&&enet_host_service(host,&e,0)>0;++budget){switch(e.type){case ENET_EVENT_TYPE_CONNECT:if(server&&e.data!=Version){enet_peer_disconnect_now(e.peer,0);break;}peer=e.peer;connected=true;break;case ENET_EVENT_TYPE_DISCONNECT:if(peer==e.peer){peer=nullptr;connected=false;}break;case ENET_EVENT_TYPE_RECEIVE:if(e.peer==peer&&e.packet->dataLength<=65536)receive(e.packet->data,e.packet->dataLength);enet_packet_destroy(e.packet);break;default:break;}}}
};
}
