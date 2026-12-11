/***************************************************************************
**                                                                        **
**  This file is part of LabAnlyser.                                      **
**                                                                        **
**  LabAnlyser is free software: you can redistribute it and/or modify ´  **
**  it under the terms of the GNU General Public License as published by  **
**  the Free Software Foundation, either version 3 of the License, or     **
**  (at your option) any later version.                                   **
**                                                                        **
**  This program is distributed in the hope that it will be useful,       **
**  but WITHOUT ANY WARRANTY; without even the implied warranty of        **
**  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         **
**  GNU General Public License for more details.                          **
**                                                                        **
**  You should have received a copy of the GNU General Public License     **
**  along with this program.  If not, see http://www.gnu.org/licenses/.   **
**                                                                        **
****************************************************************************
****************************************************************************/

#ifndef REMOTECONTROLSERVER_H
#define REMOTECONTROLSERVER_H
#include <QtWidgets>
#include <QtNetwork>
#include <QObject>
#include "../DataManagement/mapper.h"
#include "RemoteControlConnectionState.h"
#include <map>

class QTcpServer;
class QNetworkSession;

class RemoteControlServer : public QWidget
{
    Q_OBJECT
public:
    explicit RemoteControlServer( std::map<QString, ToFormMapper*> *DataContainerI = 0);
    ~RemoteControlServer() override;
    int GetPort() {return m_port-1;};

private slots:
    void acceptConnection();
   // void startTransfer();
   // void updateServerProgress();
   void HeaderReceived();
   // void updateClientProgress(qint64 numBytes);
    void displayError(QAbstractSocket::SocketError socketError);

signals:
    void MessageSender(const QString &Command, const QString &ID, InterfaceData Data);

public slots:

private:
    void PumpLargeReply();
    void ClearLargeReply();

    QTcpServer tcpServer;
    RemoteControlConnectionState ConnectionState;
    QByteArray largeReply;
    qsizetype largeReplyOffset = 0;
    int bytesToWrite;
    int bytesWritten;
    int bytesReceived;

    bool IsHeaderReceived = false;
    std::map<QString, ToFormMapper*> *DataContainer;
    QString ReceivedID;
    int debugCounter = 0;
    int m_port = 4080;


};

#endif // REMOTECONTROLSERVER_H
