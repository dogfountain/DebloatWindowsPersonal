#include "setManual.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#pragma comment(lib, "Advapi32.lib")

// Function that checks existence and configures in one go
bool configure_service_to_manual(const char* service_name) {
    SC_HANDLE scm, service;
    bool success = false;
    
    // Open Service Control Manager
    scm = OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);
    if (!scm) {
        printf("ERROR: Failed to open Service Control Manager\n");
        return false;
    }
    
    // Try to open the service
    service = OpenServiceA(scm, service_name, SERVICE_CHANGE_CONFIG);
    if (service) {
        // Configure service to manual start
        if (ChangeServiceConfigA(service, SERVICE_NO_CHANGE, SERVICE_DEMAND_START,
                                SERVICE_NO_CHANGE, NULL, NULL, NULL, NULL, NULL, NULL, NULL)) {
            printf("SUCCESS: Set service %s to Manual\n", service_name);
            success = true;
        } else {
            DWORD error = GetLastError();
            if (error == ERROR_ACCESS_DENIED) {
                printf("WARNING: Access denied for service %s (protected service)\n", service_name);
            } else {
                printf("ERROR: Failed to configure service %s (Error: %ld)\n", service_name, error);
            }
        }
        CloseServiceHandle(service);
    } else {
        DWORD error = GetLastError();
        if (error == ERROR_SERVICE_DOES_NOT_EXIST) {
            printf("INFO: Service %s does not exist\n", service_name);
            // Don't count this as failure - service doesn't exist is fine
            success = true;
        } else if (error == ERROR_ACCESS_DENIED) {
            printf("WARNING: Access denied when opening service %s\n", service_name);
        } else {
            printf("WARNING: Cannot access service %s (Error: %ld)\n", service_name, error);
        }
    }
    
    CloseServiceHandle(scm);
    return success;
}

void set_services_manual(void) {
    const char* services[] = {
        "ALG","AppIDSvc","AppMgmt","AppReadiness","AppXSvc","Appinfo","AxInstSV",
        "BDESVC","BTAGService","Browser","CDPSvc","COMSysApp","CertPropSvc",
        "ClipSVC","CscService","DcpSvc","DevQueryBroker","DeviceAssociationService",
        "DeviceInstall","DisplayEnhancementService","DmEnrollmentSvc","EFS",
        "EapHost","EntAppSvc","FDResPub","Fax","FrameServer","FrameServerMonitor",
        "GraphicsPerfSvc","HomeGroupListener","HomeGroupProvider","HvHost",
        "IEEtwCollectorService","IKEEXT","InstallService","InventorySvc",
        "IpxlatCfgSvc","KtmRm","LicenseManager","LxpSvc","MSDTC","MSiSCSI",
        "McpManagementService","MicrosoftEdgeElevationService","MixedRealityOpenXRSvc",
        "MsKeyboardFilter","NaturalAuthentication","NcaSvc","NcbService",
        "NcdAutoSetup","NetSetupSvc","Netman","NgcCtnrSvc","NgcSvc","NlaSvc",
        "PNRPAutoReg","PNRPsvc","PcaSvc","PeerDistSvc","PerfHost","PhoneSvc",
        "PlugPlay","PolicyAgent","PrintNotify","PushToInstall","QWAVE","RasAuto",
        "RasMan","RetailDemo","RmSvc","RpcLocator","SCPolicySvc","SCardSvr",
        "SDRSVC","SEMgrSvc","SNMPTRAP","SNMPTrap","SSDPSRV","ScDeviceEnum",
        "SecurityHealthService","Sense","SensorDataService","SensorService",
        "SensrSvc","SessionEnv","SharedAccess","SharedRealitySvc","SmsRouter",
        "SstpSvc","StiSvc","StorSvc","TabletInputService","TapiSrv",
        "TieringEngineService","TimeBroker","TimeBrokerSvc","TokenBroker",
        "TroubleshootingSvc","TrustedInstaller","UI0Detect","UmRdpService",
        "UsoSvc","VSS","VacSvc","WaaSMedicSvc","WalletService","WarpJITSvc",
        "WbioSrvc","WcsPlugInService","WdNisSvc","WdiServiceHost","WdiSystemHost",
        "WebClient","Wecsvc","WerSvc","WiaRpc","WinHttpAutoProxySvc","WinRM",
        "WpcMonSvc","WpnService","XblAuthManager","XblGameSave","XboxGipSvc",
        "XboxNetApiSvc","autotimesvc","bthserv","camsvc","cloudidsvc","dcsvc",
        "defragsvc","diagnosticshub.standardcollector.service","diagsvc",
        "dmwappushservice","dot3svc","edgeupdate","edgeupdatem","embeddedmode",
        "fdPHost","fhsvc","hidserv","icssvc","lfsvc","lltdsvc","lmhosts",
        "msiserver","netprofm","p2pimsvc","p2psvc","perceptionsimulation","pla",
        "seclogon","smphost","spectrum","svsvc","swprv","upnphost","vds",
        "vm3dservice","vmicguestinterface","vmicheartbeat","vmickvpexchange",
        "vmicrdv","vmicshutdown","vmictimesync","vmicvmsession","vmicvss","vmvss",
        "wbengine","wcncsvc","webthreatdefsvc","wercplsupport","wisvc","wlidsvc",
        "wlpasvc","wmiApSrv","workfolderssvc","wuauserv","wudfsvc"
    };
    
    int num_services = sizeof(services) / sizeof(services[0]);
    int success_count = 0;
    
    printf("\n=== Setting Services to Manual Start ===\n");
    printf("Processing %d services...\n\n", num_services);
    
    for (int i = 0; i < num_services; ++i) {
        if (configure_service_to_manual(services[i])) {
            success_count++;
        }
    }
    
    printf("\n=== SUMMARY ===\n");
    printf("Services processed: %d\n", num_services);
    printf("Successfully configured: %d\n", success_count); 
    printf("Failed or inaccessible: %d\n", num_services - success_count);
    printf("Service configuration completed.\n");
}