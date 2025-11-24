#include <iostream>
#include <asio.hpp>
using namespace asio;
using namespace std;
using namespace asio::ip;
using ip::tcp;
using std::string;
using std::cout;
using std::endl;


string getData(tcp::socket& socket)
{
    asio::streambuf buf;
    read_until(socket, buf, "\n");
    string data = buffer_cast<const char*>(buf.data());
    return data;
}

void sendData(tcp::socket& socket, const string& message)
{
    write(socket,
        buffer(message + "\n"));
}

int Asio_cleint2()
{
    io_service io_service;
    // socket creation 
    ip::tcp::socket client_socket(io_service);

    client_socket
        .connect(
            tcp::endpoint(
                address::from_string("127.0.0.1"),
                9999));

    // Getting username from user 
    cout << "Enter your name: ";
    string u_name, reply, response;
    getline(cin, u_name);

    // Sending username to another end 
    // to initiate the conversation 
    sendData(client_socket, u_name);

    // Infinite loop for chit-chat 
    while (true) {

        // Fetching response 
        response = getData(client_socket);

        // Popping last character "\n" 
        response.pop_back();

        // Validating if the connection has to be closed 
        if (response == "exit") {
            cout << "Connection terminated" << endl;
            break;
        }
        cout << "Server: " << response << endl;

        // Reading new message from input stream 
        cout << u_name << ": ";
        getline(cin, reply);
        sendData(client_socket, reply);

        if (reply == "exit")
            break;
    }
    return 0;
}
bool sendMessage(tcp::socket* sock, uint16_t opcode, void* data)
{
    void* fullData = malloc(sizeof(uint16_t) + sizeof(data));
    memcpy(fullData, (void*)opcode, sizeof(opcode));
    memcpy(&fullData + sizeof(uint16_t), data, sizeof(data));
    asio::write(*sock, asio::buffer(fullData, sizeof(fullData)));
    //                 ^^^^ correct type now
    // by the way, at this point, is it safe to delete fullData to prevent memory leaks?
    return true;
}


bool sendMessage2(tcp::socket* sock, uint16_t opcode, void* data)
{
    std::error_code error;
    void* fullData = malloc(sizeof(uint16_t) + sizeof(data));
    memcpy(fullData, (void*)opcode, sizeof(opcode));
    memcpy(&fullData + sizeof(uint16_t), data, sizeof(data));
    asio::write(*sock, asio::buffer(fullData, sizeof(fullData)),error);
    //                 ^^^^ correct type now
    // by the way, at this point, is it safe to delete fullData to prevent memory leaks?
    if (!error)
        return true;
    else
        return false;
}

int Test_Asio_Client() {
    asio::io_service io_service;
    //socket creation
    tcp::socket socket(io_service);
    //connection
    socket.connect(tcp::endpoint(asio::ip::address::from_string("127.0.0.1"), 1234));
    // request/message from client
    const string msg = "Hello from Client!\n";
    std::error_code error;
    asio::write(socket, asio::buffer(msg), error);
    if (!error) {
        cout << "Client sent hello message!" << endl;
    }
    else {
        cout << "send failed: " << error.message() << endl;
    }
    // getting response from server
    asio::streambuf receive_buffer;
    asio::read(socket, receive_buffer, asio::transfer_all(), error);
    if (error && error != asio::error::eof) {
        cout << "receive failed: " << error.message() << endl;
    }
    else {
        const char* data = asio::buffer_cast<const char*>(receive_buffer.data());
        cout << data << endl;
    }


    /*
    char reply[1024];
      size_t reply_length = socket.read_some(asio::buffer(reply), error);

      std::cout << "Reply is: ";
      std::cout.write(reply, reply_length);
      std::cout << "\n";
    */

    return 0;
}