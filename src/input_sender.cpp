#include "input_sender.hpp"

#ifdef _WIN32
  #include <winsock2.h>
  #include <ws2tcpip.h>
  #pragma comment(lib, "ws2_32.lib")
  using socklen_t = int;
#else
  #include <arpa/inet.h>
  #include <netinet/in.h>
  #include <sys/socket.h>
  #include <unistd.h>
  #define closesocket close
#endif

#include <cstring>

InputSender::InputSender(const std::string& host, uint16_t port)
{
#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return;
#endif
    sock_ = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock_ < 0) return;

    auto* addr = reinterpret_cast<sockaddr_in*>(addr_storage_);
    std::memset(addr, 0, sizeof(*addr));
    addr->sin_family = AF_INET;
    addr->sin_port = htons(port);
    inet_pton(AF_INET, host.c_str(), &addr->sin_addr);
}

InputSender::~InputSender()
{
    if (sock_ >= 0) closesocket(sock_);
#ifdef _WIN32
    WSACleanup();
#endif
}

bool InputSender::send(uint32_t buttons)
{
    if (sock_ < 0) return false;
    static uint32_t seq = 0;
    InputFrame frame{};
    frame.seq = seq++;
    frame.buttons = buttons;
    // frame.auth stays zero-filled until HMAC is implemented
    auto* addr = reinterpret_cast<sockaddr_in*>(addr_storage_);
    return sendto(sock_, reinterpret_cast<const char*>(&frame), sizeof(frame), 0,
                  reinterpret_cast<sockaddr*>(addr), sizeof(*addr)) ==
           static_cast<int>(sizeof(frame));
}
// bool InputSender::send(uint32_t buttons)
// {
//     if (sock_ < 0) return false;
//     static uint32_t seq = 0;
//     InputFrame frame{seq++, buttons};
//     auto* addr = reinterpret_cast<sockaddr_in*>(addr_storage_);
//     return sendto(sock_, reinterpret_cast<const char*>(&frame), sizeof(frame), 0,
//                   reinterpret_cast<sockaddr*>(addr), sizeof(*addr)) ==
//            static_cast<int>(sizeof(frame));
// }
