#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <fstream>
#include <windows.h> // UTF-8 ve Türkçe karakter desteği için eklendi

using namespace std;

// Terminal Renk Kodları (ANSI Escape Codes)
const string RESET = "\033[0m";
const string RED = "\033[31m";
const string GREEN = "\033[32m";
const string YELLOW = "\033[33m";
const string CYAN = "\033[36m";

// 1. ENCAPSULATION (Kapsülleme)
class ThreatProfile {
private:
    string threatType;
    string rawPayload;
    int severityLevel;

public:
    ThreatProfile(string type, string payload, int severity) {
        threatType = type;
        rawPayload = payload;
        severityLevel = severity;
    }

    int getSeverity() const { return severityLevel; }
    string getType() const { return threatType; }

    void printReport() const {
        // Rapor kırmızı renkte yazdırılıyor
        cout << RED << "\n[!] ANOMALİ TESPİT EDİLDİ [!]" << endl;
        cout << "Tehdit Türü      : " << threatType << endl;
        cout << "Tehlike Seviyesi : " << severityLevel << "/5" << endl;
        cout << "İzole Edilen Veri: " << rawPayload << RESET << endl;
    }
};

// 2. COUNTERMEASURE (Arayüz - Savunma Aksiyonları)
class ICountermeasure {
public:
    virtual void executeDefense(const ThreatProfile& threat) = 0;
    virtual ~ICountermeasure() = default;
};

class NetworkFirewall : public ICountermeasure {
public:
    void executeDefense(const ThreatProfile& threat) override {
        cout << RED << ">> [SİSTEM YANITI] Ağ bağlantısı kesiliyor. Port bloke edildi!" << RESET << endl;
    }
};

class HardwareSafeMode : public ICountermeasure {
public:
    void executeDefense(const ThreatProfile& threat) override {
        cout << RED << ">> [SİSTEM YANITI] Donanım korumaya alındı. Güvenli moda geçiliyor!" << RESET << endl;
    }
};

// 3. ABSTRACTION (Soyutlama)
class IReverseEngineer {
public:
    virtual void deconstructPayload(const string& rawData) = 0;
    virtual ThreatProfile* analyzeAndReport() = 0;
    virtual ~IReverseEngineer() = default;
};

// 4. INHERITANCE & POLYMORPHISM (Kalıtım ve Çok Biçimlilik)
class NetworkPacketAnalyzer : public IReverseEngineer {
private:
    string currentData;
    bool isAnomalous;

public:
    void deconstructPayload(const string& rawData) override {
        currentData = rawData;
        if (currentData.find("' OR 1=1") != string::npos || currentData.find("0xDEADBEEF") != string::npos) {
            isAnomalous = true;
        } else {
            isAnomalous = false;
        }
    }

    ThreatProfile* analyzeAndReport() override {
        if (isAnomalous) {
            return new ThreatProfile("Ağ Protokolü İhlali", currentData, 4);
        }
        return nullptr;
    }
};

class SensorTelemetryAnalyzer : public IReverseEngineer {
private:
    string currentData;
    bool isAnomalous;

public:
    void deconstructPayload(const string& rawData) override {
        currentData = rawData;
        if (currentData.find("TEMP:-999") != string::npos || currentData.find("SYS_OVERLOAD") != string::npos) {
            isAnomalous = true;
        } else {
            isAnomalous = false;
        }
    }

    ThreatProfile* analyzeAndReport() override {
        if (isAnomalous) {
            return new ThreatProfile("Donanım Manipülasyonu", currentData, 5);
        }
        return nullptr;
    }
};

// 5. MAIN
int main() {
    // Windows Terminalini UTF-8 formatına zorla (Türkçe karakterleri düzeltir)
    SetConsoleOutputCP(CP_UTF8);

    cout << CYAN << "=== IoT GÜVENLİK VE TERSİNE MÜHENDİSLİK SİMÜLASYONU ===" << RESET << endl << endl;

    vector<unique_ptr<IReverseEngineer>> analyzers;
    analyzers.push_back(unique_ptr<IReverseEngineer>(new NetworkPacketAnalyzer()));
    analyzers.push_back(unique_ptr<IReverseEngineer>(new SensorTelemetryAnalyzer()));

    NetworkFirewall firewall;
    HardwareSafeMode safeMode;

    ifstream logFile("data/telemetry_log.txt");
    string currentLine;

    if (!logFile.is_open()) {
        cerr << RED << "Hata: telemetry_log.txt dosyasi bulunamadi!" << RESET << endl;
        return 1;
    }

    while (getline(logFile, currentLine)) {
        // Normal veri akışını yeşil renkte yazdır
        cout << GREEN << "> Gelen Veri: " << currentLine << RESET << endl;
        
        for (const auto& analyzer : analyzers) {
            analyzer->deconstructPayload(currentLine);
            ThreatProfile* threat = analyzer->analyzeAndReport();
            
            if (threat != nullptr) {
                threat->printReport();
                
                if (threat->getType().find("Ağ") != string::npos) {
                    firewall.executeDefense(*threat);
                } 
                else if (threat->getType().find("Donanım") != string::npos) {
                    safeMode.executeDefense(*threat);
                }

                cout << YELLOW << "-----------------------------------" << RESET << endl;
                delete threat; 
            }
        }
    }

    logFile.close();
    cout << CYAN << "\n=== SİMÜLASYON TAMAMLANDI ===" << RESET << endl;

    return 0;
}