//VehicleConnection.cpp
#include "VehicleConnection.hpp"
#include <nlohmann/json.hpp>
#include <QHostAddress>
#include <QByteArray>

VehicleConnection::VehicleConnection(const QString& host, quint16 port)
    : m_host(host), m_port(port)
{
    // UDP is connectionless — no handshake needed.
    // bind() is optional for send-only sockets; Qt handles it lazily.
}

void VehicleConnection::send(std::tuple<double, double> input) {
    auto [steering, throttle] = input;

    // Serialize to JSON
    nlohmann::json packet = {
        {"steering", steering},
        {"throttle", throttle}
    };
    std::string payload = packet.dump();
    QByteArray datagram(payload.c_str(), static_cast<int>(payload.size()));

    // Send and check result
    qint64 written = m_socket.writeDatagram(
        datagram,
        QHostAddress(m_host),
        m_port
    );

    if (written == -1) {
        throw std::runtime_error(
            "UDP send failed: " +
            m_socket.errorString().toStdString()
        );
    }
}