import socket, struct

FRAME_FMT = "<II16s"      # seq, buttons, auth
FRAME_SIZE = struct.calcsize(FRAME_FMT)

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.bind(("0.0.0.0", 9999))
print(f"listening on 0.0.0.0:9999, frame size {FRAME_SIZE}")

while True:
    data, addr = sock.recvfrom(64)
    if len(data) != FRAME_SIZE:
        continue  # ignore malformed / old-format packets
    seq, buttons, auth = struct.unpack(FRAME_FMT, data)
    print(f"from {addr[0]} seq={seq} buttons={buttons:06b} auth={auth.hex()}")
