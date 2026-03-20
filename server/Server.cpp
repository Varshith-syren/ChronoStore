#include <iostream>
#include <sys/socket.h>   // socket(), bind(), listen(), accept() 
#include <netinet/in.h>   // sockaddr_in
#include <arpa/inet.h>    // inet_pton(), htons()
#include <unistd.h>       // close()
#include "Server.h"
#include <cstring>

using namespace std;

Server::Server(int port){
    this->port = port;
}

void Server::start(){

    // Create Socket

    server_socket = socket(AF_INET,SOCK_STREAM,0);   //socket(domain,type,protocol)

    if(server_socket == -1){cout << "'Error -> failed to create socket" << endl;
        return ;
    }

    cout << "Socket created successfully now switching to address configuration"<<endl;


    //Setup Address

    sockaddr_in serverAddress;                   //datatype to store the address of the socket
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(port);        //converts unsigned int to byte order to network byte order
    serverAddress.sin_addr.s_addr =INADDR_ANY;   //accpet any / listen to any IP to bind to 

    cout << "Socket Address configure switcing to binding" << endl;

    //Bind the socket

    bind(server_socket,(struct sockaddr*) &serverAddress,sizeof(serverAddress));  //bind the socket to the specific serverAddresses
    cout << "Server Binded successfully" << endl;

    // Listen

    listen(server_socket,5);            //the amoutn of inc connection requests (server_socket,backlog)
    cout << "Server Listening" << endl;
    

    // Accept the loop  

    while(true){

        cout << "[INFO] Waiting for client...\n";

        int client_socket = accept(server_socket, nullptr, nullptr);

        if (client_socket < 0) {
            cerr << "[ERROR] Accept failed\n";
            continue;
        }

        char buffer[1024] = {0};


        while (true) {
            int bytes = recv(client_socket, buffer, sizeof(buffer), 0);

            if (bytes <= 0) {
                cout << "[INFO] Client disconnected\n";
                break;
            }

            cout << "[CLIENT] " << buffer << endl;

            string response = "OK\n";
            send(client_socket, response.c_str(), response.size(), 0);

            memset(buffer, 0, sizeof(buffer));
        }

        close(client_socket);

    }

    close(server_socket);

}

int Server::getPort(){
    return this->port;
}

int Server::setPort(){
    return this->port;
}


int main(){

    Server server(9090);
    server.start();
   return 0;
}