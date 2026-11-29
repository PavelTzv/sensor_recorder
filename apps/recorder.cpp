#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cerrno>
#include <cstring>
#include <string>
#include <cstdint>
#include <array>

constexpr uint16_t kPort = 5000;

int main() {
    std::cout << "Recorder startet...\n";

    //Socket öffnet
    int fd = socket(AF_INET, SOCK_DGRAM, 0);

    //Fehler abfangen
    if(fd==-1) {
        std::cerr << "socket: " << std::strerror(errno) << "\n";
        return 1;
    }

    //Socket-Nummer ausgabe
    std::cout << fd << "\n";
    

    //Socket Adresse zuordnen
    sockaddr_in addr {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(kPort);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    //Fehler bei Bind
    socklen_t len = sizeof(addr);
    if(bind(fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr))==-1) {
        std::cerr << "bind: " << std::strerror(errno) << "\n";
        close(fd);
        return 1;
    }
    //Irgendwo Fehler und keine Adresse vorhanden
    if(getsockname(fd, reinterpret_cast<sockaddr*>(&addr), &len)==-1) {
        std::cerr << "Kein socket erstellt: " << std::strerror(errno) << "\n";
        close(fd);
        return 1;
    }
    //Port ausgabe
    std::cout << "Lausche auf UDP-Port " << ntohs(addr.sin_port) << "\n";

    //Absender speichern
    std::array<char, 1500> buf{};

    while(true) {
        sockaddr_in absender{};
        socklen_t absender_len  = sizeof(absender);

        ssize_t pack_len = recvfrom(fd, buf.data(), buf.size(), 0, reinterpret_cast<sockaddr*>(&absender), &absender_len);

        if(pack_len==-1) {
            std::cerr << "Fehler beim Erhalten des Packetes: " << std::strerror(errno) << "\n";
            break;
        }

        std::cout << "Anzahl Bytes: " << pack_len << "\n";
        std::cout << "Absender-Port: " << ntohs(absender.sin_port) << "\n";
        std::cout << "Inhalt: " << std::string(buf.data(), static_cast<size_t>(pack_len)) << "\n";
    }

    //Close bei cin "QUIT"
    //std::string eingabez;
    //while(eingabez != "QUIT" && std::getline(std::cin, eingabez)) {}

    close(fd);
    return 0;
}