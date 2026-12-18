#pragma once
#include <QtWidgets/QWidget>
#include <sstream>
#include <QMutex>
#include <QString>
#include <QtNetwork>
#include <QTcpServer>
#include <QTcpSocket>
#include <vector>
#include <cstdint>
#ifdef Q_OS_WIN
#include <winsock2.h>
using qmv_socket_t = SOCKET;
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cerrno>
using qmv_socket_t = int;
#ifndef SOCKADDR_IN
#define SOCKADDR_IN sockaddr_in
#endif
#ifndef SOCKADDR
#define SOCKADDR sockaddr
#endif
#ifndef INVALID_SOCKET
#define INVALID_SOCKET (-1)
#endif
#ifndef SOCKET_ERROR
#define SOCKET_ERROR (-1)
#endif
inline int closesocket(qmv_socket_t s) { return ::close(s); }
inline int WSAGetLastError() { return errno; }
#endif
//using namespace std;

#pragma region MitTcpSocket
#pragma region ASCII
class MitTcpSocket : public QWidget
{
public:
	MitTcpSocket(void);
	~MitTcpSocket(void);

	//连接三菱PLC；
	bool Connect(QString key, QString ip = "192.168.3.39", int port = 8192);
	//断开三菱PLC；
	void Disconnect(QString key);
	//写入16位寄存器；
	bool Write1D(QString key, QString device, short value);
	//写入32位寄存器；
	bool Write2D(QString key, QString device, int value);
	//读取16位寄存器；
	bool Read1D(QString key, QString device, short& value);
	//读取32位寄存器；
	bool Read2D(QString key, QString device, int& value);
	//置位辅助继电器M；
	bool SetM(QString key, QString device);
	//复位辅助继电器M；
	bool RstM(QString key, QString device);
	//置位锁存继电器L；
	bool SetL(QString key, QString device);
	//复位锁存继电器L；
	bool RstL(QString key, QString device);

private:
	//双字转两个单字；
	void DWordToSWord(int int32Num, int &int16Num_L, int &int16Num_H);
	//两个单字转双字；
	void SWordToDWord(int int16Num_L, int int16Num_H, int &int32Num);

private:
	QTcpSocket m_socket;
	bool m_connected;
};
#pragma endregion

#pragma region Binary
class MitTcpSocket_Binary : public QWidget
{
public:
	MitTcpSocket_Binary(void);
	~MitTcpSocket_Binary(void);

	bool Connect_Binary(QString key, std::string ip = "192.168.3.39", int port = 8192);
	void Disconnect_Binary(QString key);
	bool Write1D_Binary(QString key, std::string device, short value);
	bool Write2D_Binary(QString key, std::string device, int32_t value);
	short Read1D_Binary(QString key, std::string device);
	int Read2D_Binary(QString key, std::string device);
	bool ReadM_Binary(QString key, std::string device);
	bool WriteM_Binary(QString key, std::string device, bool value);

private:
	std::string Int16ToHexConvert(short value);
	std::string Int32ToHexConvert(int32_t value);
	std::string Int48ToHexConvert(int64_t value);
	std::string Int64ToHexConvert(int64_t value);
	std::string Int32ToHexConvert2(int32_t value);
	bool SendMessg(std::string msg);
	std::string ReceiveMsg();
	std::string& std_string_format(std::string& _str, const char * _Fromat, ...);

private:
	qmv_socket_t m_socket;
	bool m_connected;
	QMutex mutex;
};
#pragma endregion
#pragma endregion
