#include "QModBusApp.h"
#include <QtWidgets/QApplication>
#include "VictronGatewayModuleSettings.h"
#include "ModBusDataTransportMgr.h"

VictronGatewayModuleSettings* theVictronGatewayModuleSettings = nullptr;
ModBusDataTransportMgr* theModBusDataTransportMgr = nullptr;

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
	QString configFilePath = "..\\config\\VictronGatewayConfig.ini"; // Default config file path
	theVictronGatewayModuleSettings = new VictronGatewayModuleSettings();
    theVictronGatewayModuleSettings->readConfig(configFilePath);
	theModBusDataTransportMgr = new ModBusDataTransportMgr();
  
    QModBusApp window;
    window.show();
    return app.exec();
}
