#ifndef SERVER_H
#define SERVER_H


class Server{

    private : 
        int port;
        int server_socket;

    public :

        Server(int port);
        void start();
        int getPort();
        int setPort();
    
};


#endif