#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <fstream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

#pragma comment(lib, "ws2_32.lib")

class RecLog{
    private:
    std::string FileName;
    int bytes;
    WSADATA wsa;
    SOCKET server_socket;
    void WriteFile(std::string& fileName, char& p){
        std::cout << fileName;
        std::fstream fileOut(fileName, std::ios::out | std::ios::app);
        if (fileOut.is_open()) {
            fileOut << &p;
            fileOut.close();
        }/*  else {
            //std::cerr << "Error opening file" << std::endl;
        } */
    }
    void SockInit(){
        WSAStartup(MAKEWORD(2,2), &wsa);
        server_socket = socket(AF_INET, SOCK_STREAM, 0);
        sockaddr_in server;
        server.sin_family = AF_INET;
        server.sin_port = htons(8888);
        server.sin_addr.s_addr = INADDR_ANY;

        bind(server_socket, (sockaddr*)&server, sizeof(server));
    }
    public:
    RecLog(){
        sockaddr_in client_addr;
        int client_len = sizeof(client_addr);
        auto L = []()->std::string{
            auto now = std::chrono::system_clock::now();
            std::time_t t = std::chrono::system_clock::to_time_t(now);
            std::stringstream ss;
            ss << std::put_time(std::localtime(&t), "%Y-%m-%d-%H-%M-%S");

            return ss.str();
        };
        
        SockInit();
        
        listen(server_socket, 1);

        std::cout << "Waiting for connection...\n";
        SOCKET client_socket = accept(server_socket, (sockaddr*)&client_addr, &client_len);

        std::cout << "Client connected!\n";
        FileName = L() + '-' + (std::string)inet_ntoa(client_addr.sin_addr) + ".txt"; //+ inet_ntoa(client_addr.sin_addr)
        //std::cout<<FileName;
        std::ofstream MyFile(FileName); MyFile.close();
        char buffer;

        while (true) {

            bytes = recv(client_socket, &buffer, 1, 0);

            if (bytes <= 0) {break;}

            std::cout << buffer << std::flush;
            WriteFile(FileName, buffer);
        }
    }
    ~RecLog(){
        closesocket(server_socket);
        WSACleanup();
    }
};

int main() {
    RecLog r;
}