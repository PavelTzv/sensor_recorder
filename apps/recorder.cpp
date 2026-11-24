#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cerrno>
#include <cstring>
#include <string>
#include <cstdint>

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

    socklen_t len = sizeof(addr);

    if(bind(fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr))==-1) {
        std::cerr << "bind: " <<std::strerror(errno) << "\n";
        close(fd);
        return 1;
    }

    if(getsockname(fd, reinterpret_cast<sockaddr*>(&addr), &len)==-1) {
        std::cerr << "Kein socket erstellt: " << std::strerror(errno) << "\n";
        close(fd);
        return 1;
    }
    
    std::cout << "Lausche auf UDP-Port " << ntohs(addr.sin_port) << "\n";


    //Close bei cin "QUIT"
    std::string eingabez;
    while(eingabez != "QUIT" && std::getline(std::cin, eingabez)) {}
    close(fd);
    return 0;
}