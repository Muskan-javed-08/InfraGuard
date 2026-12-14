#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <sstream>
#include <limits>
#include <cctype>
#include <vector>
using namespace std;

struct Bridge {
    int id;
    string category;
    string name;
    string location;
    string type;
    double latitude;
    double longitude;
};

struct Damage {
    int reportID;
    int bridgeID;
    string inspectionDate;
    string damageType;
    string damageLocation;
    string severity;
    string inspectorName;
    string description;
    string imagePath;
};

Bridge bridges[50];
Damage reports[100];

int bridgeCount = 0;
int reportCount = 0;

void addDamageReport(int infrastructureID = -1);

string toUpper(string text) {
    transform(text.begin(), text.end(), text.begin(), ::toupper);
    return text;
}

int calculateScore(string severity) {
    severity = toUpper(severity);
    if (severity == "HIGH") return 3;
    if (severity == "MEDIUM") return 2;
    if (severity == "LOW") return 1;
    return 0;
}

bool bridgeExists(int id) {
    for (int i = 0; i < bridgeCount; i++) {
        if (bridges[i].id == id) return true;
    }
    return false;
}

int findBridgeIndex(int id) {
    for (int i = 0; i < bridgeCount; i++) {
        if (bridges[i].id == id) return i;
    }
    return -1;
}

void saveBridges() {
    ofstream file("bridges.txt");

    for (int i = 0; i < bridgeCount; i++) {
        file << bridges[i].id << "|"
             << bridges[i].category << "|"
             << bridges[i].name << "|"
             << bridges[i].location << "|"
             << bridges[i].type << "|"
             << bridges[i].latitude << "|"
             << bridges[i].longitude << endl;
    }

    file.close();
}

void loadBridges() {
    ifstream file("bridges.txt");
    string line;

    while (getline(file, line) && bridgeCount < 50) {
        stringstream ss(line);
        string fields[7];
        int count = 0;

        while (count < 7 && getline(ss, fields[count], '|'))
            count++;

        if (count != 4 && count != 7) continue;

        stringstream convert(fields[0]);
        int id;

        if (!(convert >> id) || bridgeExists(id)) continue;

        bridges[bridgeCount].id = id;

        if (count == 4) {
            bridges[bridgeCount].category = "Bridge";
            bridges[bridgeCount].name = fields[1];
            bridges[bridgeCount].location = fields[2];
            bridges[bridgeCount].type = fields[3];
            bridges[bridgeCount].latitude = 0;
            bridges[bridgeCount].longitude = 0;
        }
        else {
            bridges[bridgeCount].category = fields[1];
            bridges[bridgeCount].name = fields[2];
            bridges[bridgeCount].location = fields[3];
            bridges[bridgeCount].type = fields[4];

            stringstream lat(fields[5]);
            stringstream lon(fields[6]);

            if (!(lat >> bridges[bridgeCount].latitude))
                bridges[bridgeCount].latitude = 0;

            if (!(lon >> bridges[bridgeCount].longitude))
                bridges[bridgeCount].longitude = 0;
        }

        bridgeCount++;
    }

    file.close();
}

void saveReports() {
    ofstream file("reports.txt");

    for (int i = 0; i < reportCount; i++) {
        file << reports[i].reportID << "|"
             << reports[i].bridgeID << "|"
             << reports[i].inspectionDate << "|"
             << reports[i].damageType << "|"
             << reports[i].damageLocation << "|"
             << reports[i].severity << "|"
             << reports[i].inspectorName << "|"
             << reports[i].description << "|"
             << reports[i].imagePath << endl;
    }

    file.close();
}

void loadReports() {
    ifstream file("reports.txt");
    string line;

    while (getline(file, line) && reportCount < 100) {
        stringstream ss(line);
        string fields[9];
        int fieldCount = 0;

        while (fieldCount < 9 && getline(ss, fields[fieldCount], '|'))
            fieldCount++;

        int rID, bID;

        if (fieldCount < 5) continue;

        stringstream convert1(fields[0]);
        stringstream convert2(fields[1]);

        if (!(convert1 >> rID) || !(convert2 >> bID)) continue;
        if (!bridgeExists(bID)) continue;

        reports[reportCount].reportID = rID;
        reports[reportCount].bridgeID = bID;

        if (fieldCount == 5) {
            reports[reportCount].inspectionDate = "Not recorded";
            reports[reportCount].damageType = fields[2];
            reports[reportCount].damageLocation = "Not recorded";
            reports[reportCount].severity = fields[3];
            reports[reportCount].inspectorName = "Not recorded";
            reports[reportCount].description = fields[4];
            reports[reportCount].imagePath = "No image";
        }
        else if (fieldCount >= 8) {
            reports[reportCount].inspectionDate = fields[2];
            reports[reportCount].damageType = fields[3];
            reports[reportCount].damageLocation = fields[4];
            reports[reportCount].severity = fields[5];
            reports[reportCount].inspectorName = fields[6];
            reports[reportCount].description = fields[7];

            if (fieldCount >= 9)
                reports[reportCount].imagePath = fields[8];
            else
                reports[reportCount].imagePath = "No image";
        }
        else {
            continue;
        }

        reportCount++;
    }

    file.close();
}

int nextReportID() {
    int highestID = 0;

    for (int i = 0; i < reportCount; i++) {
        if (reports[i].reportID > highestID)
            highestID = reports[i].reportID;
    }

    return highestID + 1;
}

void registerBridge() {
    if (bridgeCount >= 50) {
        cout << "\nInfrastructure storage is full!\n";
        return;
    }

    int categoryChoice;

    cout << "\n========== REGISTER INFRASTRUCTURE ==========\n";
    cout << "1. Bridge\n";
    cout << "2. Road\n";
    cout << "Enter choice: ";
    cin >> categoryChoice;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nInvalid type selection!\n";
        return;
    }

    if (categoryChoice != 1 && categoryChoice != 2) {
        cout << "\nPlease select 1 for Bridge or 2 for Road.\n";
        return;
    }

    string category = (categoryChoice == 1) ? "Bridge" : "Road";

    int id;

    cout << "Enter Infrastructure ID: ";
    cin >> id;

    if (cin.fail() || id <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nInvalid ID! Enter a positive whole number.\n";
        return;
    }

    while (bridgeExists(id)) {
        cout << "This ID is already used by a bridge or road. Enter a new ID: ";
        cin >> id;

        if (cin.fail() || id <= 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid ID! Registration cancelled.\n";
            return;
        }
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    bridges[bridgeCount].id = id;
    bridges[bridgeCount].category = category;

    cout << "Enter " << category << " Name: ";
    getline(cin, bridges[bridgeCount].name);

    cout << "Enter " << category << " Location: ";
    getline(cin, bridges[bridgeCount].location);

    cout << "Enter " << category << " Type/Description: ";
    getline(cin, bridges[bridgeCount].type);

    cout << "Enter Latitude (or 0 if unknown): ";
    cin >> bridges[bridgeCount].latitude;

    if (cin.fail() || bridges[bridgeCount].latitude < -90 ||
        bridges[bridgeCount].latitude > 90) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nInvalid latitude! Registration cancelled.\n";
        return;
    }

    cout << "Enter Longitude (or 0 if unknown): ";
    cin >> bridges[bridgeCount].longitude;

    if (cin.fail() || bridges[bridgeCount].longitude < -180 ||
        bridges[bridgeCount].longitude > 180) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nInvalid longitude! Registration cancelled.\n";
        return;
    }

    bridgeCount++;
    saveBridges();

    cout << "\n" << category << " registered successfully!\n";
    cout << "\nNow enter the first inspection details.\n";

    addDamageReport(id);
}

bool validDateFormat(string date) {
    if (date.length() != 10) return false;
    if (date[4] != '-' || date[7] != '-') return false;

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit(date[i])) return false;
    }

    return true;
}

void addDamageReport(int infrastructureID) {
    if (reportCount >= 100) {
        cout << "\nDamage report storage is full!\n";
        return;
    }

    int id = infrastructureID;

    cout << "\n========== DAMAGE INSPECTION ==========\n";

    if (id == -1) {
        cout << "Enter Infrastructure ID: ";
        cin >> id;
    }
    else {
        cout << "Infrastructure ID: " << id << endl;
    }

    if (!bridgeExists(id)) {
        cout << "\nInfrastructure not found! Please register it first.\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    reports[reportCount].reportID = nextReportID();
    reports[reportCount].bridgeID = id;

    do {
        cout << "Enter Inspection Date (YYYY-MM-DD): ";
        getline(cin, reports[reportCount].inspectionDate);

        if (!validDateFormat(reports[reportCount].inspectionDate))
            cout << "Invalid date format! Example: 2026-12-13\n";

    } while (!validDateFormat(reports[reportCount].inspectionDate));

    cout << "Enter Inspector Name: ";
    getline(cin, reports[reportCount].inspectorName);

    cout << "\nSelect Damage Type:\n";
    cout << "1. Crack\n";
    cout << "2. Pothole\n";
    cout << "3. Corrosion\n";
    cout << "4. Surface Damage\n";
    cout << "5. Other\n";
    cout << "Enter choice: ";

    int damageChoice;
    cin >> damageChoice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    switch (damageChoice) {
        case 1: reports[reportCount].damageType = "Crack"; break;
        case 2: reports[reportCount].damageType = "Pothole"; break;
        case 3: reports[reportCount].damageType = "Corrosion"; break;
        case 4: reports[reportCount].damageType = "Surface Damage"; break;
        case 5:
            cout << "Enter Damage Type: ";
            getline(cin, reports[reportCount].damageType);
            break;
        default:
            cout << "Invalid choice. Inspection cancelled.\n";
            return;
    }

    cout << "Enter Exact Damage Location: ";
    getline(cin, reports[reportCount].damageLocation);

    do {
        cout << "Enter Severity (Low / Medium / High): ";
        getline(cin, reports[reportCount].severity);

        reports[reportCount].severity =
            toUpper(reports[reportCount].severity);

        if (reports[reportCount].severity != "LOW" &&
            reports[reportCount].severity != "MEDIUM" &&
            reports[reportCount].severity != "HIGH")
            cout << "Invalid severity! Please try again.\n";

    } while (reports[reportCount].severity != "LOW" &&
             reports[reportCount].severity != "MEDIUM" &&
             reports[reportCount].severity != "HIGH");

    cout << "Enter Damage Description: ";
    getline(cin, reports[reportCount].description);

    cout << "Enter Image Filename or Path (or type No image): ";
    getline(cin, reports[reportCount].imagePath);

    if (reports[reportCount].imagePath.empty())
        reports[reportCount].imagePath = "No image";

    reportCount++;
    saveReports();

    cout << "\nInspection saved successfully!\n";
    cout << "Report ID: " << reports[reportCount - 1].reportID;
    cout << "\nImage Path: " << reports[reportCount - 1].imagePath << endl;
}

int countBridgeReports(int bridgeID) {
    int count = 0;

    for (int i = 0; i < reportCount; i++) {
        if (reports[i].bridgeID == bridgeID)
            count++;
    }

    return count;
}

string calculatePriority(int bridgeID) {
    int highest = 0;

    for (int i = 0; i < reportCount; i++) {
        if (reports[i].bridgeID == bridgeID) {
            int score = calculateScore(reports[i].severity);

            if (score > highest)
                highest = score;
        }
    }

    if (highest == 3) return "HIGH";
    if (highest == 2) return "MEDIUM";
    if (highest == 1) return "LOW";

    return "NO DATA";
}

int calculateRisk(int bridgeID) {
    int count = countBridgeReports(bridgeID);
    string priority = calculatePriority(bridgeID);

    if (count == 0) return 0;

    int risk = 0;

    if (priority == "LOW") risk = 25;
    else if (priority == "MEDIUM") risk = 60;
    else if (priority == "HIGH") risk = 90;

    risk = risk + ((count - 1) * 5);

    if (risk > 100) risk = 100;

    return risk;
}

string riskCategory(int risk) {
    if (risk >= 70) return "HIGH";
    if (risk >= 40) return "MEDIUM";
    if (risk > 0) return "LOW";

    return "NO DATA";
}

string getRecommendation(string priority) {
    if (priority == "HIGH")
        return "Urgent professional inspection is recommended.";

    if (priority == "MEDIUM")
        return "Professional inspection should be scheduled.";

    if (priority == "LOW")
        return "Continue monitoring and schedule routine inspection.";

    return "No damage reports available. Arrange a routine inspection.";
}

void calculateInspectionPriority() {
    int id;

    cout << "\nEnter Infrastructure ID: ";
    cin >> id;

    if (!bridgeExists(id)) {
        cout << "\nInfrastructure not found!\n";
        return;
    }

    cout << "\n========== INSPECTION PRIORITY ==========\n";
    cout << "\nInfrastructure ID: " << id;
    cout << "\nTotal Reports: " << countBridgeReports(id);
    cout << "\nHighest Severity: " << calculatePriority(id);
    cout << "\nRisk Score: " << calculateRisk(id) << "/100";
    cout << "\nPriority Category: "
         << riskCategory(calculateRisk(id)) << endl;
}

void viewBridges() {
    if (bridgeCount == 0) {
        cout << "\nNo infrastructure registered yet.\n";
        return;
    }

    cout << "\n========== REGISTERED INFRASTRUCTURE ==========\n";

    for (int i = 0; i < bridgeCount; i++) {
        cout << "\nInfrastructure ID: " << bridges[i].id;
        cout << "\nCategory: " << bridges[i].category;
        cout << "\nName: " << bridges[i].name;
        cout << "\nLocation: " << bridges[i].location;
        cout << "\nType/Description: " << bridges[i].type;
        cout << "\nLatitude: " << bridges[i].latitude;
        cout << "\nLongitude: " << bridges[i].longitude << endl;
    }
}

void viewHistory() {
    if (reportCount == 0) {
        cout << "\nNo damage reports available.\n";
        return;
    }

    cout << "\n========== INSPECTION HISTORY ==========\n";

    for (int i = 0; i < reportCount; i++) {
        cout << "\nReport ID: " << reports[i].reportID;
        cout << "\nInfrastructure ID: " << reports[i].bridgeID;
        cout << "\nInspection Date: " << reports[i].inspectionDate;
        cout << "\nDamage Type: " << reports[i].damageType;
        cout << "\nDamage Location: " << reports[i].damageLocation;
        cout << "\nSeverity: " << reports[i].severity;
        cout << "\nInspector: " << reports[i].inspectorName;
        cout << "\nDescription: " << reports[i].description;
        cout << "\nImage Path: " << reports[i].imagePath << endl;
    }
}

void compareReports() {
    int id;

    cout << "\nEnter Infrastructure ID: ";
    cin >> id;

    if (!bridgeExists(id)) {
        cout << "\nInfrastructure not found!\n";
        return;
    }

    int first = -1;
    int second = -1;

    for (int i = 0; i < reportCount; i++) {
        if (reports[i].bridgeID == id) {
            if (first == -1 ||
                reports[i].reportID > reports[first].reportID) {
                second = first;
                first = i;
            }
            else if (second == -1 ||
                     reports[i].reportID > reports[second].reportID) {
                second = i;
            }
        }
    }

    if (first == -1 || second == -1) {
        cout << "\nAt least two reports are required for comparison.\n";
        return;
    }

    cout << "\n========== REPORT COMPARISON ==========\n";

    cout << "\nLatest Report ID: " << reports[first].reportID;
    cout << "\nInspection Date: " << reports[first].inspectionDate;
    cout << "\nDamage: " << reports[first].damageType;
    cout << "\nDamage Location: " << reports[first].damageLocation;
    cout << "\nSeverity: " << reports[first].severity;

    cout << "\n\nPrevious Report ID: " << reports[second].reportID;
    cout << "\nInspection Date: " << reports[second].inspectionDate;
    cout << "\nDamage: " << reports[second].damageType;
    cout << "\nDamage Location: " << reports[second].damageLocation;
    cout << "\nSeverity: " << reports[second].severity;

    int latest = calculateScore(reports[first].severity);
    int previous = calculateScore(reports[second].severity);

    cout << "\n\nComparison Result: ";

    if (latest > previous)
        cout << "Reported severity has increased.\n";
    else if (latest < previous)
        cout << "Reported severity has decreased.\n";
    else
        cout << "Reported severity is unchanged.\n";

    cout << "\nNote: This compares recorded severity labels, not measured physical damage.\n";
}

void rankAllBridges() {
    if (bridgeCount == 0) {
        cout << "\nNo infrastructure registered.\n";
        return;
    }

    int order[50];

    for (int i = 0; i < bridgeCount; i++)
        order[i] = i;

    for (int i = 0; i < bridgeCount - 1; i++) {
        for (int j = i + 1; j < bridgeCount; j++) {
            if (calculateRisk(bridges[order[j]].id) >
                calculateRisk(bridges[order[i]].id)) {
                int temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            }
        }
    }

    cout << "\n========== INFRASTRUCTURE PRIORITY RANKING ==========\n";

    for (int i = 0; i < bridgeCount; i++) {
        int index = order[i];

        cout << "\nRank: " << i + 1;
        cout << "\nInfrastructure ID: " << bridges[index].id;
        cout << "\nInfrastructure Name: " << bridges[index].name;
        cout << "\nHighest Severity: "
             << calculatePriority(bridges[index].id);
        cout << "\nRisk Score: "
             << calculateRisk(bridges[index].id) << "/100\n";
    }
}

void maintenanceRecommendation() {
    int id;

    cout << "\nEnter Infrastructure ID: ";
    cin >> id;

    if (!bridgeExists(id)) {
        cout << "\nInfrastructure not found!\n";
        return;
    }

    string priority = calculatePriority(id);

    cout << "\n========== MAINTENANCE RECOMMENDATION ==========\n";
    cout << "\nInfrastructure: " << id;
    cout << "\nHighest Severity: " << priority;
    cout << "\nRecommendation: " << getRecommendation(priority);
    cout << "\n\nThis is a preliminary software recommendation, not an engineering assessment.\n";
}

void projectDashboard() {
    int low = 0, medium = 0, high = 0, noData = 0;

    for (int i = 0; i < bridgeCount; i++) {
        string priority = calculatePriority(bridges[i].id);

        if (priority == "LOW") low++;
        else if (priority == "MEDIUM") medium++;
        else if (priority == "HIGH") high++;
        else noData++;
    }

    cout << "\n========== INFRAGUARD DASHBOARD ==========\n";
    cout << "\nTotal Registered Infrastructure: " << bridgeCount;
    cout << "\nTotal Damage Reports: " << reportCount;
    cout << "\nInfrastructure with High Severity: " << high;
    cout << "\nInfrastructure with Medium Severity: " << medium;
    cout << "\nInfrastructure with Low Severity: " << low;
    cout << "\nInfrastructure without Reports: " << noData << endl;
}

void smartRiskAnalysis() {
    int id;

    cout << "\nEnter Infrastructure ID: ";
    cin >> id;

    if (!bridgeExists(id)) {
        cout << "\nInfrastructure not found!\n";
        return;
    }

    int risk = calculateRisk(id);

    cout << "\n========== SMART RISK ANALYSIS ==========\n";
    cout << "\nInfrastructure ID: " << id;
    cout << "\nTotal Damage Reports: " << countBridgeReports(id);
    cout << "\nHighest Severity: " << calculatePriority(id);
    cout << "\nRisk Score: " << risk << "/100";
    cout << "\nRisk Category: " << riskCategory(risk);

    cout << "\n\nNote: The risk score is a demonstration heuristic, not a validated engineering risk measurement.\n";
}

void automaticAlerts() {
    if (bridgeCount == 0) {
        cout << "\nNo infrastructure available.\n";
        return;
    }

    int order[50];

    for (int i = 0; i < bridgeCount; i++)
        order[i] = i;

    for (int i = 0; i < bridgeCount - 1; i++) {
        for (int j = i + 1; j < bridgeCount; j++) {
            if (calculateRisk(bridges[order[j]].id) >
                calculateRisk(bridges[order[i]].id)) {
                int temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            }
        }
    }

    cout << "\n========== AUTOMATIC ALERT CENTER ==========\n";

    for (int i = 0; i < bridgeCount; i++) {
        int index = order[i];
        int risk = calculateRisk(bridges[index].id);

        cout << "\nInfrastructure ID: " << bridges[index].id;
        cout << "\nInfrastructure Name: " << bridges[index].name;
        cout << "\nRisk Score: " << risk << "/100";
        cout << "\nAlert Level: " << riskCategory(risk);
        cout << "\nAction: "
             << getRecommendation(calculatePriority(bridges[index].id));
        cout << "\n--------------------------------------------\n";
    }
}

void generateInspectionReport() {
    int id;

    cout << "\nEnter Infrastructure ID for the inspection report: ";
    cin >> id;

    int index = findBridgeIndex(id);

    if (index == -1) {
        cout << "\nInfrastructure not found!\n";
        return;
    }

    ofstream file("InfraGuard_Inspection_Report.txt");

    if (!file) {
        cout << "\nUnable to create the inspection report file.\n";
        return;
    }

    int total = countBridgeReports(id);
    int risk = calculateRisk(id);
    string priority = calculatePriority(id);

    file << "============================================\n";
    file << "              INFRAGUARD\n";
    file << "       INSPECTION REPORT\n";
    file << "============================================\n\n";

    file << "BRIDGE INFORMATION\n";
    file << "Infrastructure ID: " << bridges[index].id << endl;
    file << "Infrastructure Name: " << bridges[index].name << endl;
    file << "Location: " << bridges[index].location << endl;
    file << "Infrastructure Type/Description: " << bridges[index].type << endl;

    file << "\n--------------------------------------------\n";
    file << "DAMAGE REPORT SUMMARY\n";
    file << "--------------------------------------------\n";

    file << "Total Damage Reports: " << total << endl;
    file << "Highest Reported Severity: " << priority << endl;
    file << "Risk Score: " << risk << "/100" << endl;
    file << "Risk Category: " << riskCategory(risk) << endl;

    file << "\n--------------------------------------------\n";
    file << "RECORDED DAMAGE DETAILS\n";
    file << "--------------------------------------------\n";

    if (total == 0) {
        file << "No damage reports have been recorded for this bridge.\n";
    }
    else {
        for (int i = 0; i < reportCount; i++) {
            if (reports[i].bridgeID == id) {
                file << "\nReport ID: " << reports[i].reportID << endl;
                file << "Inspection Date: " << reports[i].inspectionDate << endl;
                file << "Damage Type: " << reports[i].damageType << endl;
                file << "Damage Location: " << reports[i].damageLocation << endl;
                file << "Severity: " << reports[i].severity << endl;
                file << "Inspector: " << reports[i].inspectorName << endl;
                file << "Description: " << reports[i].description << endl;
                file << "Image Path: " << reports[i].imagePath << endl;
            }
        }
    }

    file << "\n--------------------------------------------\n";
    file << "MAINTENANCE RECOMMENDATION\n";
    file << "--------------------------------------------\n";

    file << getRecommendation(priority) << endl;

    file << "\nIMPORTANT DISCLAIMER\n";
    file << "This report is generated using recorded user inputs and\n";
    file << "a demonstration-based risk scoring formula. It is not an\n";
    file << "AI structural diagnosis, certified safety assessment, or\n";
    file << "replacement for inspection by qualified engineers.\n";

    file << "\n============================================\n";
    file << "         END OF INSPECTION REPORT\n";
    file << "============================================\n";

    file.close();

    cout << "\nInspection report generated successfully!";
    cout << "\nFile Name: InfraGuard_Inspection_Report.txt\n";
}

int main() {
    loadBridges();
    loadReports();

    int choice;

    do {
        cout << "\n\n============================================";
        cout << "\n                INFRAGUARD";
        cout << "\n============================================";
        cout << "\n1. Register New Infrastructure (Bridge/Road)";
        cout << "\n2. Report Infrastructure Damage";
        cout << "\n3. Calculate Inspection Priority";
        cout << "\n4. View All Infrastructure";
        cout << "\n5. View Inspection History";
        cout << "\n6. Compare Latest Damage Reports";
        cout << "\n7. Rank All Infrastructure by Priority";
        cout << "\n8. Generate Maintenance Recommendation";
        cout << "\n9. Project Dashboard";
        cout << "\n10. Smart Risk Analysis";
        cout << "\n11. Automatic Alert Center";
        cout << "\n12. Generate Professional Inspection Report";
        cout << "\n13. Exit";
        cout << "\n============================================";
        cout << "\nEnter your choice: ";

        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid input! Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                registerBridge();
                break;

            case 2:
                addDamageReport();
                break;

            case 3:
                calculateInspectionPriority();
                break;

            case 4:
                viewBridges();
                break;

            case 5:
                viewHistory();
                break;

            case 6:
                compareReports();
                break;

            case 7:
                rankAllBridges();
                break;

            case 8:
                maintenanceRecommendation();
                break;

            case 9:
                projectDashboard();
                break;

            case 10:
                smartRiskAnalysis();
                break;

            case 11:
                automaticAlerts();
                break;

            case 12:
                generateInspectionReport();
                break;

            case 13:
                cout << "\nThank you for using InfraGuard!\n";
                break;

            default:
                cout << "\nInvalid choice! Please select 1-13.\n";
        }

    } while (choice != 13);

    return 0;
}

