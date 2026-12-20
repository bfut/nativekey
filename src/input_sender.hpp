#pragma once
#include <cstdint>
#include <string>

struct InputFrame {
    uint32_t seq;
    uint32_t buttons;      // bit0=W bit1=A bit2=S bit3=D bit4=dot bit5=dash
    uint8_t  auth[16];     // reserved for HMAC; zero-filled for now
};

class InputSender {
public:
    InputSender(const std::string& host, uint16_t port);
    ~InputSender();
    InputSender(const InputSender&) = delete;
    InputSender& operator=(const InputSender&) = delete;

    bool send(uint32_t buttons);

private:
    int sock_ = -1;
    // opaque storage for sockaddr_in so the header doesn't drag in winsock/netinet
    alignas(16) unsigned char addr_storage_[16]{};
};
