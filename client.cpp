#include <iostream>
#include <boost/asio.hpp>
#include <string>

using boost::asio::ip::tcp;

int main(int argc, char *argv[])
{
    try
    {
        // All programs that use Asio need an io_context object.
        boost::asio::io_context io_context;

        // A resolver is used to find the server's endpoint.
        // It translates a hostname (or IP address) and port into a list of endpoints.
        tcp::resolver resolver(io_context);
        tcp::resolver::results_type endpoints = resolver.resolve("127.0.0.1", "1234");

        // The socket is the object that will connect to the server.
        tcp::socket socket(io_context);

        // Connect to the server using the endpoints found by the resolver.
        std::cout << "Connecting to the server..." << std::endl;
        boost::asio::connect(socket, endpoints);
        std::cout << "Connected!" << std::endl;

        // The message to send to the server.
        std::string message = "Hello from the client!\n";

        // Write the message to the socket.
        boost::asio::write(socket, boost::asio::buffer(message));

        std::cout << "Message sent: " << message << std::endl;

        boost::asio::streambuf buffer;
        boost::asio::read_until(socket, buffer, '\n');
        std::string received_message;
        std::istream is(&buffer);
        std::getline(is, received_message);
        std::cout << received_message;
    }
    catch (std::exception &e)
    {
        std::cerr << "Exception: " << e.what() << std::endl;
    }

    return 0;
}
