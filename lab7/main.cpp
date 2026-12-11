#include <arpa/inet.h>
#include <csignal>
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

bool send_line(int fd, const std::string& line) {
    std::string data = line + '\n';
    std::size_t offset = 0;
    while (offset < data.size()) {
        auto n = send(fd, data.data() + offset, data.size() - offset, 0);
        if (n <= 0) return false;
        offset += static_cast<std::size_t>(n);
    }
    return true;
}

bool read_line(int fd, std::string& line) {
    line.clear();
    char ch;
    while (recv(fd, &ch, 1, 0) == 1) {
        if (ch == '\n') return true;
        line += ch;
    }
    return false;
}

#ifdef TCP_MODE
constexpr bool tcp = true;
#else
constexpr bool tcp = false;
#endif

int server(int fd, const sockaddr_in& addr) {
    if (bind(fd, reinterpret_cast<const sockaddr*>(&addr), sizeof(addr)) < 0)
        return 1;
    if (tcp && listen(fd, 1) < 0) return 1;
    std::cout << (tcp ? "TCP" : "UDP") << " server 127.0.0.1:54000\n";
    if (!tcp) {
        char buf[1024];
        for (;;) {
            auto n = recvfrom(fd, buf, sizeof(buf), 0, nullptr, nullptr);
            if (n < 0) return 1;
            std::string line(buf, static_cast<std::size_t>(n));
            std::cout << "Received: " << line << '\n';
            if (line == "/quit") return 0;
        }
    }

    int peer = accept(fd, nullptr, nullptr);
    if (peer < 0) return 1;
    std::string line;
    int result = 0;
    while (read_line(peer, line)) {
        std::cout << "Received: " << line << '\n';
        if (!send_line(peer, line)) { result = 1; break; }
        if (line == "/quit") break;
    }
    close(peer);
    return result;
}

int client(int fd, const sockaddr_in& addr) {
    auto dst = reinterpret_cast<const sockaddr*>(&addr);
    if (tcp && connect(fd, dst, sizeof(addr)) < 0) return 1;
    std::string line, reply;
    while (std::getline(std::cin, line)) {
        if (tcp) {
            if (!send_line(fd, line) || !read_line(fd, reply)) return 1;
            std::cout << "Reply: " << reply << '\n';
        } else {
            if (line.size() > 1024) {
                std::cerr << "UDP message exceeds 1024 bytes\n";
                continue;
            }
            if (sendto(fd, line.data(), line.size(), 0, dst, sizeof(addr)) < 0)
                return 1;
        }
        if (line == "/quit") break;
    }
    return 0;
}

int main() {
    std::signal(SIGPIPE, SIG_IGN);
    std::cout << std::unitbuf;
    int fd = socket(AF_INET, tcp ? SOCK_STREAM : SOCK_DGRAM, 0);
    if (fd < 0) { std::cerr << "socket failed\n"; return 1; }
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(54000);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
#ifdef SERVER_MODE
    int result = server(fd, addr);
#else
    int result = client(fd, addr);
#endif
    close(fd);
    if (result != 0) std::cerr << "Network operation failed\n";
    return result;
}
