//VehicleConnection.h
#pragma once
#include <QString>
#include <QUdpSocket>
#include <stdexcept>
#include <tuple>

class VehicleConnection {
public:
    explicit VehicleConnection(const QString& host, quint16 port);

    // Sends steering + throttle to the ESP32.
    // Values expected in [-1.0, 1.0].
    void send(std::tuple<double, double> input);

    bool isReady() const;

private:
    QUdpSocket  m_socket;
    QString     m_host;
    quint16     m_port;
};