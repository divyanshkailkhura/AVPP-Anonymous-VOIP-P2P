#include <iostream>
#include <boost/asio.hpp>
#include <string>

int main() {
    boost::asio::io_context io;
    boost::asio::ip::tcp::acceptor acc(io, boost::asio::ip::tcp::endpoint(boost::asio::ip::address::from_string("127.0.0.1"), 1234));

    boost::asio::ip::tcp::socket skt(io);

    acc.accept(skt);

    boost::asio::streambuf buffer;

    boost::asio::read_until(skt, buffer, '\n');

    std::string received_message;
    std::istream is(&buffer);
    std::getline(is, received_message);
    
    std::cout << "Received message: " << received_message << std::endl;
    
    boost::asio::write(skt, boost::asio::buffer("The Server has recieved your message!\n"));
    return 0;
}