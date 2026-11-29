#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cerrno>
#include <cstring>
#include <string>
#include <cstdint>
#include <array>
#include <arpa/inet.h> //inet_pton: Lesbare adresse in Masschinell wandelnt
#include <thread>
#include <chrono>

constexpr uint16_t kPort = 5000;

int main(int argc, char* argv[]) {
	std::cout << "Fake_sensor startet...\n";

	int fd = socket(AF_INET, SOCK_DGRAM, 0);

	if(fd==-1) {
		std::cerr << "Socket: " << std::strerror(errno) << "\n";
		return(1);
	}

	sockaddr_in des_addr {};
	des_addr.sin_family = AF_INET;
	des_addr.sin_port = htons(kPort);

	const char* des_addr_p = "127.0.0.1";

	if(argc>1){
		des_addr_p = argv[1];
	}

	if(inet_pton(AF_INET, des_addr_p, &des_addr.sin_addr)!=1) {
		std::cerr << "Zieladresse fehlerhaft!\n";
		close(fd);
		return 1;
	}

	uint32_t counter = 0;

	while(counter <= 100){
		std::string msg = "Hello no." + std::to_string(counter);
		if(sendto(fd, msg.data(), msg.size(), 0, reinterpret_cast<sockaddr*>(&des_addr), sizeof(des_addr))==-1) {
			std::cerr << "Sending error: " << std::strerror(errno) << "\n";
			close(fd);
			return 1;
		}
		++counter;
		std::this_thread::sleep_for(std::chrono::seconds(1));
	}
	close(fd);
	std::cout << "Fake_sensor wird beendet.\n";
	return 0;
}
