#define WIN32_LEAN_AND_MEAN
#include <WinSock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <cstring>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

const char* SERVER_IPADDRESS = "192.168.43.120";
const char* PLAYER_NAME = "SHU";
const unsigned short SERVER_PORT = 58888;

bool RecvAll(SOCKET sock, char* data, int size)
{
    int total = 0;

    while (total < size)
    {
        int ret = recv(sock, data + total, size - total, 0);

        if (ret <= 0) return false;

        total += ret;
    }

    return true;
}

int main()
{
    WSADATA wsaData;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
        return -1;

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == INVALID_SOCKET)
    {
        WSACleanup();
        return -1;
    }

    SOCKADDR_IN serverSockAddress = {};
    serverSockAddress.sin_family = AF_INET;
    serverSockAddress.sin_port = htons(SERVER_PORT);

    if (inet_pton(AF_INET, SERVER_IPADDRESS,
        &serverSockAddress.sin_addr) != 1)
    {
        cout << "IPアドレスが正しくありません。" << endl;
        closesocket(sock);
        WSACleanup();
        return -1;
    }

    // サーバーに接続
    if (connect(sock, (SOCKADDR*)&serverSockAddress,
        sizeof(serverSockAddress)) == SOCKET_ERROR)
    {
        cout << "サーバーへの接続に失敗しました。" << endl;
        closesocket(sock);
        WSACleanup();
        return -1;
    }

    cout << "サーバーに接続しました！" << endl;
    cout << "ワードの配布を待っています..." << endl;

    // ワードを受信
    char word[64] = {};

    if (!RecvAll(sock, word, sizeof(word)))
    {
        cout << "ワードの受信に失敗しました。" << endl;
    }
    else
    {
        cout << endl;
        cout << "====================" << endl;
        cout << "あなたのワードは：" << endl;
        cout << word << endl;
        cout << "====================" << endl;
    }

    cout << "Enterキーで終了します。" << endl;
    cin.get();

    closesocket(sock);
    WSACleanup();

    return 0;
}
