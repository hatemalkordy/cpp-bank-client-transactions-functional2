#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fstream>
#include <cmath>
#include <limits>
#include <cctype>

using namespace std;

// Start Global Rulse
const string ClaintsFileName = "claints.txt";
const string UsersFileName = "users.txt";

enum enServTybe {
    ShowClaintList = 1,
    AddNewClaintOption = 2,
    DeletClaint = 3,
    UbdateClaintInfo = 4,
    FindClaint = 5,
    Transactions = 6,
    ManageUsers = 7,
    Logout = 8,
};

enum enMainMenueAccessability {
    eAll = -1,
    pListClients   = 1,   
    pAddNewClient  = 2,  
    pDeleteClient  = 4,   
    pUpdateClients = 8,   
    pFindClient    = 16,
    pTranactions   = 32, 
    pManageUsers   = 64  
};

struct sClaint
{
    string AcountNumber;
    string fullName;
    string phoneNumber;
    string pinCode;
    double AcountBalance;
    bool MarkforDelet = false;
};

struct sUsers
{
    string UserName;
    string Password;
    short Accessability = 0;
    bool MarkUserforDelet = false;
};
sUsers CurrentUser;

int ReadInt(string message) {
    int n;
    cout << message;
    while (!(cin >> n)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input, enter a number: ";
    }
    return n;
}

int ReadNumber() {
    return ReadInt("What do you want to do ? \n");
}
// Everything connect to read

bool AskYesNo(string message) {
    char c;
    cout << message;
    cin >> c;
    return toupper(c) == 'Y';
}

// Start Premisions For Control
bool CheckAccessPermission(enMainMenueAccessability Permission)
{
    if (CurrentUser.Accessability == enMainMenueAccessability::eAll)
        return true;

    if ((Permission & CurrentUser.Accessability) == Permission)
        return true;
    else
        return false;
}

short ReadPermissionsToSet() {
    if (AskYesNo("Do you want to give him Full Access (Y/N) : "))
        return -1;

    short Permissions = 0;
    cout << "\nDo you want to give access to :\n";

    // one line functions for Abstraction
    if (AskYesNo("Show Client List (Y/N) : "))  Permissions += enMainMenueAccessability::pListClients;
    if (AskYesNo("Add New Client (Y/N) : "))    Permissions += enMainMenueAccessability::pAddNewClient;
    if (AskYesNo("Delete Client (Y/N) : "))     Permissions += enMainMenueAccessability::pDeleteClient;
    if (AskYesNo("Update Client (Y/N) : "))     Permissions += enMainMenueAccessability::pUpdateClients;
    if (AskYesNo("Find Client (Y/N) : "))       Permissions += enMainMenueAccessability::pFindClient;
    if (AskYesNo("Transactions (Y/N) : "))      Permissions += enMainMenueAccessability::pTranactions;
    if (AskYesNo("Manage Users (Y/N) : "))      Permissions += enMainMenueAccessability::pManageUsers;

    return Permissions;
}
// End Premisions For Control

string ReadAcountNumber() {
    string AcountNumberEntered;
    cout << "Please Enter Account Number : ";
    getline(cin >> ws, AcountNumberEntered);
    return AcountNumberEntered;
}

vector <string> SplitString(string record, string dalim) {
    vector <string> vString;
    short pos = 0;
    string sWord;

    while ((pos = record.find(dalim)) != std::string::npos)
    {
        sWord = record.substr(0, pos);
        if (sWord != "")
        {
            vString.push_back(sWord);
        }
        record.erase(0, pos + dalim.length());
    }

    if (record != "")
    {
        vString.push_back(record);
    }

    return vString;
}

// Stert User Functions

string ReadUserNameAndPass(string messege) {
    string UsernameAndPass;
    cout << messege;
    getline(cin >> ws, UsernameAndPass);
    return UsernameAndPass;
}

sUsers ConvertLineToRecordUsers(string line, string seperator = "#//#" ) {
    sUsers User;
    vector <string> vUsers = SplitString(line, seperator);

    if (vUsers.size() >= 3) {
        User.UserName = vUsers[0];
        User.Password = vUsers[1];
        User.Accessability = stoi(vUsers[2]);
    }

    return User;
}

string ConvertRecordToLineInUser(sUsers User, string seperator = "#//#" ) {
    string stUserRecord = "";

    stUserRecord += User.UserName + seperator;
    stUserRecord += User.Password + seperator;
    stUserRecord += to_string(User.Accessability);

    return stUserRecord;
}

vector <sUsers> LoadUsersDataFromFile(string FileName) {
    vector <sUsers> vUsers;
    fstream MyFile;

    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        string line;
        sUsers user;
        while (getline(MyFile, line))
        {
            if (line != "")
            {
                user = ConvertLineToRecordUsers(line);
                vUsers.push_back(user);
            }
        }
        MyFile.close();
    }
    
    return vUsers;
}

bool FindUserByUserNameAndPassword(string UserNameEntered, string PaswwordEn, sUsers &User) {
    vector <sUsers> vUsers = LoadUsersDataFromFile(UsersFileName);
    for (sUsers u : vUsers)
    {
        if (u.UserName == UserNameEntered && u.Password == PaswwordEn)
        {
            User = u;
            return true;
        }
    }
    return false; 
}

bool FindUserByUserName(string UserNameEntered, sUsers &User) {
    vector <sUsers> vUsers = LoadUsersDataFromFile(UsersFileName);
    for (sUsers u : vUsers)
    {
        if (u.UserName == UserNameEntered)
        {
            User = u;
            return true;
        }
    }
    return false; 
}

// End User Functions

sClaint ConvertLineToRecord(string line, string seperator = "#//#" ) {
    sClaint Claint;
    vector <string> vClaintData = SplitString(line, seperator);

    if (vClaintData.size() >= 5) {
        Claint.AcountNumber = vClaintData[0];
        Claint.fullName = vClaintData[1];
        Claint.phoneNumber = vClaintData[2];
        Claint.pinCode = vClaintData[3];
        Claint.AcountBalance = stod(vClaintData[4]);
    }

    return Claint;
}

string ConvertRecordToLine(sClaint Claint, string seperator = "#//#" ) {
    string stClaintRecord = "";

    stClaintRecord += Claint.AcountNumber + seperator;
    stClaintRecord += Claint.fullName + seperator;
    stClaintRecord += Claint.phoneNumber + seperator;
    stClaintRecord += Claint.pinCode + seperator;
    stClaintRecord += to_string(Claint.AcountBalance);

    return stClaintRecord;
}

vector <sClaint> LoadClaintsDataFromFile(string FileName) {
    vector <sClaint> vClaints;
    fstream MyFile;

    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        string line;
        sClaint claint;
        while (getline(MyFile, line))
        {
            if (line != "")
            {
                claint = ConvertLineToRecord(line);
                vClaints.push_back(claint);
            }
        }
        MyFile.close();
    }
    
    return vClaints;
}

bool FindClaintByAcountNumber(string AcountNumberEntered, sClaint &Claint) {
    vector <sClaint> vClaints = LoadClaintsDataFromFile(ClaintsFileName);

    for (sClaint c : vClaints)
    {
        if (c.AcountNumber == AcountNumberEntered)
        {
            Claint = c;
            return true;
        }
    }

    return false; 
}

void AddDataToFile(string FileName, string DataStrLine) {
    fstream MyFile;

    MyFile.open(FileName, ios::out | ios::app);

    if (MyFile.is_open())
    {
        MyFile << DataStrLine << endl;
        MyFile.close();
    }
}

vector <sClaint> SaveClaintsDataToFile(string filename, vector <sClaint> vClaints) {
    fstream MyFile;
    MyFile.open(filename, ios::out);

    string DataLine;
    if (MyFile.is_open())
    {
        for (sClaint c : vClaints)
        {
            DataLine = ConvertRecordToLine(c);
            MyFile << DataLine << endl;
        }
        
        MyFile.close();
    }
    
    return vClaints;
}

void PrintClaintData(sClaint claint) {
    cout << "The Following Is The Client Details :-- " << endl;
    cout << "\n Account Number : " << claint.AcountNumber;
    cout << "\n Full Name      : " << claint.fullName;
    cout << "\n Phone Number   : " << claint.phoneNumber;
    cout << "\n PIN Code       : " << claint.pinCode;
    cout << "\n Account Balance: " << claint.AcountBalance;
}
// End Global Rulse

// Start Show Main Menu Screen
void ShowMainMenu() {
    system("cls");

    cout << "\n======================================================================\n";
    cout << "                            MAIN MENU SCREEN                            ";
    cout << "\n======================================================================\n";

    cout << "--  Show Claint List : (1)\n";
    cout << "--  Add New Claint : (2)\n";
    cout << "--  Delet Claint : (3)\n";
    cout << "--  Update Claint Info : (4)\n";
    cout << "--  Find Claint : (5)\n";
    cout << "--  Tranactions : (6)\n";
    cout << "--  Manage Users : (7)\n";
    cout << "--  Logout : (8)\n";

    cout << "\n======================================================================\n";
    cout << "                            MAIN MENU SCREEN                            ";
    cout << "\n======================================================================\n";
}
// // End Show Main Menu Screen

// Start Print Claint With Same Acount Number Entered
void ShowAccessDeniedMessage() {
    cout << "\nYou Dont Have Permissions TO Adjust \n";
}

void PrintClaintWithSameAcountNumber() {

    if (!CheckAccessPermission(enMainMenueAccessability::pFindClient))
    {
        ShowAccessDeniedMessage();
        ShowMainMenu();
        return;
    }

    vector <sClaint> vClaints = LoadClaintsDataFromFile(ClaintsFileName);
    sClaint claint;
    string AcountNumber = ReadAcountNumber();

    if (FindClaintByAcountNumber(AcountNumber, claint))
    {
        PrintClaintData(claint);
    } else {
        cout << "Client With Account Number Not Found .\n"; 
    }
}
// End Print Claint With Same Acount Number Entered

// Start Update Section 
void ReadNewClaintInfo(sClaint &Claint) {

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\n\n";

    cout << "Enter a new FallName : ";
    getline(cin, Claint.fullName);

    cout << endl;

    cout << "Enter a new Phone Number : ";
    getline(cin, Claint.phoneNumber); 

    cout << endl;

    cout << "Enter a new PIN Code : ";
    getline(cin, Claint.pinCode);

    cout << endl;

    cout << "Enter a new Acount Balance : ";
    cin >> Claint.AcountBalance;
}

bool UpdateClaintData() {

    if (!CheckAccessPermission(enMainMenueAccessability::pUpdateClients))
    {
        ShowAccessDeniedMessage();
        ShowMainMenu();
        return false;
    }

    vector <sClaint> vClaints = LoadClaintsDataFromFile(ClaintsFileName);
    sClaint claint;
    char Choose = 'n';
    string AcountNumber = ReadAcountNumber();

    if (FindClaintByAcountNumber(AcountNumber, claint))
    {
        PrintClaintData(claint);

        cout << "\nAre you sure you want to Update this client (Y / N) : ";
        cin >> Choose;

        if (Choose == 'y' || Choose == 'Y')
        {
            for (sClaint &c : vClaints)
            {
                if (c.AcountNumber == AcountNumber)
                {
                    ReadNewClaintInfo(c);
                    break;
                }
            }
            SaveClaintsDataToFile(ClaintsFileName, vClaints);
            cout << "\nThe client Data Updared Successfully\n";
            return true;
        }
        return false;
        
    } else {
        cout << "Client With Account Number Not Found .\n"; 
        return false;
    }
}

// End Update Section 

// start Delete Section
bool MarkClaintToDelet(string AcountNumberEntered, vector <sClaint> &vClaints) {
    for (sClaint &c : vClaints)
    {
        if (c.AcountNumber == AcountNumberEntered)
        {
            c.MarkforDelet = true;
            return true;
        }
    }
    return false;
}

vector <sClaint> SaveClaintsDataToFileAfterDelet(string filename, vector <sClaint> vClaints) {
    fstream MyFile;
    MyFile.open(filename, ios::out);

    string DataLine;
    if (MyFile.is_open())
    {
        for (sClaint c : vClaints)
        {
            if (c.MarkforDelet == false)
            {
                DataLine = ConvertRecordToLine(c);
                MyFile << DataLine << endl;
            }
        }
        
        MyFile.close();
    }
    return vClaints;
}

bool DeletClaintFromeFile() {

    if (!CheckAccessPermission(enMainMenueAccessability::pDeleteClient))
    {
        ShowAccessDeniedMessage();
        ShowMainMenu();
        return false;
    }

    vector <sClaint> vClaints = LoadClaintsDataFromFile(ClaintsFileName);
    sClaint claint;
    char Choose = 'n';
    string AcountNumber = ReadAcountNumber();

    if (FindClaintByAcountNumber(AcountNumber, claint))
    {
        PrintClaintData(claint);

        cout << "Are you sure you want to delete this client (Y / N) : ";
        cin >> Choose;

        if (Choose == 'y' || Choose == 'Y')
        {
            MarkClaintToDelet(AcountNumber, vClaints);
            SaveClaintsDataToFileAfterDelet(ClaintsFileName, vClaints);
            vClaints = LoadClaintsDataFromFile(ClaintsFileName);
            cout << "\nThe client Deleted Successfully\n";
            return true;
        }
        return false;
        
    } else {
        cout << "Client With Account Number Was Not Found .\n"; 
        return false;
    }
    
}
// End Delete Section

// Start Add New Claint Screen
bool ClaintExitByAcountNumber(string filename, string AcountNumberEntered) {

    vector <sClaint> vClaints;
    fstream MyFile;
    MyFile.open(filename, ios::in);

    if (MyFile.is_open())
    {
        string line;
        sClaint Claint;
        while (getline(MyFile, line))
        {
            Claint = ConvertLineToRecord(line);
            if (Claint.AcountNumber == AcountNumberEntered)
            {
                MyFile.close();
                return true;
            }
            vClaints.push_back(Claint);
        }
        
        MyFile.close();
    }
    
    return false;
}

sClaint ReadNewClaint() {

    sClaint Claint;

    cout << "Enter Your Code : ";
    getline(cin >> ws, Claint.AcountNumber);

    while (ClaintExitByAcountNumber(ClaintsFileName, Claint.AcountNumber))
    {
        cout << "Claint With Acount Number ( " << Claint.AcountNumber << " ) is already exists , Enter another Acount nNumber ?" << endl;
        getline(cin >> ws, Claint.AcountNumber);
    }

    cout << "Enter Your Name : ";
    getline(cin, Claint.fullName);

    cout << "Enter Your Phone Number : ";
    getline(cin, Claint.phoneNumber);

    cout << "Enter Your PIN code : ";
    getline(cin, Claint.pinCode);

    cout << "Enter Your Acount Ballance : ";
    cin >> Claint.AcountBalance;

    return Claint;
}

void AddNewClaint() {
    sClaint Claint;
    Claint = ReadNewClaint();
    AddDataToFile(ClaintsFileName, ConvertRecordToLine(Claint));
}

void AddClaints() {

    if (!CheckAccessPermission(enMainMenueAccessability::pAddNewClient))
    {
        ShowAccessDeniedMessage();
        ShowMainMenu();
        return;
    }

    char Answer = 'n';

    do
    {
        system("cls");

        cout << "Adding a new claint ? \n\n";
        AddNewClaint();
        cout << "\nClaint Add done Successfully\n";

        cout << "Do you want add more claints ? \n";
        cin >> Answer;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

    } while (Answer == 'Y' || Answer == 'y');
    
}
// End Add New Claint Screen

// Start Print Claint Screen
void PtintClaint(sClaint Claint) {
    cout << "|" << setw(15) << Claint.AcountNumber;
    cout << "|" << setw(40) << Claint.fullName;
    cout << "|" << setw(12) << Claint.phoneNumber;
    cout << "|" << setw(10) << Claint.pinCode;
    cout << "|" << setw(12) << Claint.AcountBalance;
}

bool PrintAllClaint() {

    if (!CheckAccessPermission(enMainMenueAccessability::pListClients))
    {
        ShowAccessDeniedMessage();
        ShowMainMenu();
        return false;
    } 

    vector <sClaint> vClaints = LoadClaintsDataFromFile(ClaintsFileName);

    if (!vClaints.empty())
    {
        cout << "\n\t\t\t\t\t Claints List ( " << vClaints.size() << " ) Claint(s) .";
    cout << "\n---------------------------------------------------------------------------------------";
    cout << "\n---------------------------------------------------------------------------------------\n" << endl;
    
    cout << "|" << left << setw(15) << "Acount Number";
    cout << "|" << left << setw(40) << "Fall Name";
    cout << "|" << left << setw(12) << "Phone Number";
    cout << "|" << left << setw(10) << "PIN Code";
    cout << "|" << left << setw(12) << "Acount Balance";
    
    cout << "\n---------------------------------------------------------------------------------------";
    cout << "\n---------------------------------------------------------------------------------------\n";

    for (sClaint c : vClaints)
    {
        PtintClaint(c);
        cout << endl;
    }

    cout << "\n-----------------------------------------------------------------";
    cout << "\n-----------------------------------------------------------------\n" << endl;
    return true;
    } else
    {
        cout << "\n------------------------FILE IS EMPTY-----------------------\n";
        return false;
    }

}
// End Print Claint Screen

// Start Show Main Menu Screen
// void ShowMainMenu() {
//     cout << "\n======================================================================\n";
//     cout << "                            MAIN MENU SCREEN                            ";
//     cout << "\n======================================================================\n";

//     cout << "--  Show Claint List : (1)\n";
//     cout << "--  Add New Claint : (2)\n";
//     cout << "--  Delet Claint : (3)\n";
//     cout << "--  Update Claint Info : (4)\n";
//     cout << "--  Find Claint : (5)\n";
//     cout << "--  Tranactions : (6)\n";
//     cout << "--  Manage Users : (7)\n";
//     cout << "--  Logout : (8)\n";

//     cout << "\n======================================================================\n";
//     cout << "                            MAIN MENU SCREEN                            ";
//     cout << "\n======================================================================\n";
// }
// // End Show Main Menu Screen

// Start End Screen
void ShowEndScreen() {
    cout << "\n======================================================================\n";
    cout << "                          THE END OF PROGRAM :-)                         ";
    cout << "\n======================================================================\n";
}
// End End Screen

// Start Transaction Screen
enum enTranTybe {
    Deposit = 1,
    Withdraw = 2,
    TotalBallance = 3,
    MainMenuScreenInTransactions = 4,
};

void GoBackToTransactionsMenu() {
    cout << "\n\nPress any key to go back to Transactions Menu... \n";
    system("pause");
}

void ShowTransactionScreen() {
    system("cls");
    cout << "\n======================================================================\n";
    cout << "                          MAIN TRANACTION SCREEN                        ";
    cout << "\n======================================================================\n";

    cout << "[1]-- Deposit. \n";
    cout << "[2]-- Withdraw. \n";
    cout << "[3]-- Total Ballance. \n";
    cout << "[4]-- Main Menu. \n";

    cout << "\n======================================================================\n";
    cout << "                          MAIN TRANACTION SCREEN                        ";
    cout << "\n======================================================================\n";
}

bool DepositSection() {
    vector <sClaint> vClaints = LoadClaintsDataFromFile(ClaintsFileName);
    double amount = 0;
    string AcountNumber = ReadAcountNumber();

    for (sClaint &c : vClaints)
    {
        if (c.AcountNumber == AcountNumber)
        {
            PrintClaintData(c);

            cout << "\n\nHow much do you want to deposit? ";
            cin >> amount;

            c.AcountBalance += amount;

            SaveClaintsDataToFile(ClaintsFileName, vClaints);

            cout << "\nDeposit done successfully. Your Balance now: " << c.AcountBalance << endl;
            return true;
        }
    }

    cout << "Client With Account Number Was Not Found .\n"; 
    return false;
}

bool WithdrawSection() {
    vector <sClaint> vClaints = LoadClaintsDataFromFile(ClaintsFileName);
    double amount = 0;
    string AcountNumber = ReadAcountNumber();

    for (sClaint &c : vClaints)
    {
        if (c.AcountNumber == AcountNumber)
        {
            PrintClaintData(c);

            cout << "\n\nHow much do you want to withdraw? ";
            cin >> amount;
            
            while (amount > c.AcountBalance)
            {
                cout << "\nAmount Exceeds Balance, you can't withdraw up to : " << c.AcountBalance;
                cout << "\nPlease Enter Another Amount: ";
                cin >> amount;
            }

            c.AcountBalance -= amount;

            SaveClaintsDataToFile(ClaintsFileName, vClaints);

            cout << "\nWithdraw done successfully. Your Balance now: " << c.AcountBalance << endl;
            return true;
        }
    }

    cout << "Client With Account Number Was Not Found .\n"; 
    return false;
}

void TotalBallanceSection() {
    vector <sClaint> vClaints = LoadClaintsDataFromFile(ClaintsFileName);
    double TotalAmount = 0;

    cout << "\n|" << left << setw(15) << "Acount Number";
    cout << "|" << left << setw(40) << "Full Name";
    cout << "|" << left << setw(12) << "Balance" << endl;
    cout << "----------------------------------------------------------------------\n";

    for (sClaint &c : vClaints)
    {
        cout << "|" << left << setw(15) << c.AcountNumber;
        cout << "|" << left << setw(40) << c.fullName;
        cout << "|" << left << setw(12) << c.AcountBalance << endl;
        TotalAmount += c.AcountBalance;
    }

    cout << "\n                    Total Balance = " << TotalAmount << endl;
    cout << "=======================================================================\n";
}

void MainTransationsScreen() {

    if (!CheckAccessPermission(enMainMenueAccessability::pTranactions))
    {
        ShowAccessDeniedMessage();
        ShowMainMenu();
        return;
    }

    enTranTybe TransTybe;

    do
    {
        system("cls");
        ShowTransactionScreen();
        TransTybe = (enTranTybe)ReadNumber();

        switch (TransTybe)
        {
        case enTranTybe::Deposit:
            system("cls");
            DepositSection();
            GoBackToTransactionsMenu();
            break;
        
        case enTranTybe::Withdraw:
            system("cls");
            WithdrawSection();
            GoBackToTransactionsMenu();
            break;

        case enTranTybe::TotalBallance:
            system("cls");
            TotalBallanceSection();
            GoBackToTransactionsMenu();
            break;
        
        case enTranTybe::MainMenuScreenInTransactions:
            ShowMainMenu();
            break;
        
        }

    } while (TransTybe != enTranTybe::MainMenuScreenInTransactions);
    
}
// End Transaction Screen

// Stert Manage Users Screen 
enum enManageUsers {
    ListUsers = 1,
    enAddNewUser = 2,
    DeletUser = 3,
    UpdateUser = 4,
    FindUser = 5,
    MainMenuScreen = 6,
};

void GoBackToManageUsersMenu() {
    cout << "\n\nPress any key to go back to Manage Users Menu... \n";
    system("pause");
}

// Start Print Users Screen
void PtintUser(sUsers User) {
    cout << "|" << left << setw(15) << User.UserName;
    // cout << "|" << setw(20) << string(User.Password.length(), '*'); \\ for securety
    cout << "|" << left << setw(20) << User.Password;
    cout << "|" << left << setw(12) << User.Accessability;
}

bool PrintAllUsers() {

    vector <sUsers> vUsers = LoadUsersDataFromFile(UsersFileName);

    if (!vUsers.empty())
    {
        cout << "\n\t\t\t\t Users List ( " << vUsers.size() << " ) User(s) .";
        cout << "\n-----------------------------------------------------------------------";
        cout << "\n-----------------------------------------------------------------------\n" << endl;
        
        cout << "|" << left << setw(15) << "User Name";
        cout << "|" << left << setw(20) << "Password";
        cout << "|" << left << setw(12) << "Accessability";
        
        cout << "\n-----------------------------------------------------------------------";
        cout << "\n-----------------------------------------------------------------------\n";

        for (sUsers u : vUsers)
        {
            PtintUser(u);
            cout << endl;
        }

        cout << "\n-----------------------------------------------------------------------";
        cout << "\n-----------------------------------------------------------------------\n" << endl;
        return true;
    } 
    else
    {
        cout << "\n------------------------FILE IS EMPTY-----------------------\n";
        return false;
    }
}
// End Print Users Screen

// Start Add New User Screen
bool UserExitByUsername(string filename, string UserName) {

    vector <sUsers> vUsers;
    fstream MyFile;
    MyFile.open(filename, ios::in);

    if (MyFile.is_open())
    {
        string line;
        sUsers User;
        while (getline(MyFile, line))
        {
            User = ConvertLineToRecordUsers(line);
            if (User.UserName == UserName)
            {
                MyFile.close();
                return true;
            }
            vUsers.push_back(User);
        }
        
        MyFile.close();
    }
    
    return false;
}

sUsers ReadNewUser() {

    sUsers User;

    cout << "Enter User Name : ";
    getline(cin >> ws, User.UserName);

    while (UserExitByUsername(UsersFileName, User.UserName))
    {
        cout << "User With Username ( " << User.UserName << " ) already exists, Enter another Username : " << endl;
        getline(cin >> ws, User.UserName);
    }

    cout << "Enter Your Password : ";
    getline(cin, User.Password);

    cout << endl;

    User.Accessability = ReadPermissionsToSet();

    return User;
}

void AddNewUser() {
    sUsers User;
    User = ReadNewUser();
    AddDataToFile(UsersFileName, ConvertRecordToLineInUser(User));
}

void AddUsers() {

    char Answer = 'n';

    do
    {
        system("cls");

        cout << "Adding a new User ? \n\n";
        AddNewUser();
        cout << "\n User Add done Successfully\n";

        cout << "Do you want add more Users ? (Y/N): \n";
        cin >> Answer;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

    } while (Answer == 'Y' || Answer == 'y');
    
}
// End Add New User Screen

// Start Delete User Section
bool MarkUserToDelet(string UserNameEntered, vector <sUsers> &vUsers) {
    for (sUsers &u : vUsers)
    {
        if (u.UserName == UserNameEntered)
        {
            u.MarkUserforDelet = true;
            return true;
        }
    }
    return false;
}

vector <sUsers> SaveUsersDataToFileAfterDelet(string filename, vector <sUsers> vUsers) {
    fstream MyFile;
    MyFile.open(filename, ios::out);

    string DataLine;
    if (MyFile.is_open())
    {
        for (sUsers u : vUsers)
        {
            if (u.MarkUserforDelet == false)
            {
                DataLine = ConvertRecordToLineInUser(u);
                MyFile << DataLine << endl;
            }
        }
        
        MyFile.close();
    }

    return vUsers;
}

bool DeletUsersFromeFile() {

    vector <sUsers> vUser = LoadUsersDataFromFile(UsersFileName);
    sUsers user;
    char Choose = 'n';
    string UsernameEntered = ReadUserNameAndPass("Pleas Enter A UseerName : ");

    if (UsernameEntered == "Admin")
    {
        cout << "\n\nYou cannot Delete This User." << endl;
        return false;
    }

    if (FindUserByUserName(UsernameEntered, user))
    {
        PtintUser(user);

        cout << "Are you sure you want to delete this User (Y / N) : ";
        cin >> Choose;

        if (Choose == 'y' || Choose == 'Y')
        {
            MarkUserToDelet(UsernameEntered, vUser);
            SaveUsersDataToFileAfterDelet(UsersFileName, vUser);
            vUser = LoadUsersDataFromFile(UsersFileName);
            cout << "\nThe User Deleted Successfully\n";
            return true;
        }
        return false;
        
    } else {
        cout << "User With User Name Was Not Found .\n"; 
        return false;
    }
    
}
// End Delete User Section

// Start Update User Section 
void ReadNewUserInfo(sUsers &User) {

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\n\n";

    cout << endl;

    cout << "Enter a new Password : ";
    getline(cin, User.Password); 

    User.Accessability = ReadPermissionsToSet();

}

bool UpdateUserData() {

    vector <sUsers> vUser = LoadUsersDataFromFile(UsersFileName);
    sUsers User;
    char Choose = 'n';

    string UsernameEntered = ReadUserNameAndPass("Pleas Enter A User Name : ");

    if (FindUserByUserName(UsernameEntered, User))
    {
        PtintUser(User);

        cout << "\nAre you sure you want to Update this User (Y / N) : ";
        cin >> Choose;

        if (Choose == 'y' || Choose == 'Y')
        {
            for (sUsers &u : vUser)
            {
                if (u.UserName == UsernameEntered)
                {
                    ReadNewUserInfo(u);
                    break;
                }
            }
            SaveUsersDataToFileAfterDelet(UsersFileName, vUser);
            cout << "\nThe User Data Updared Successfully\n";
            return true;
        }
        return false;
        
    } else {
        cout << "User With User Name Not Found .\n"; 
        return false;
    }
}
// End Update User Section

// Start Print User With Same UserName Entered
void PrintUserWithSameUserName() {

    vector <sUsers> vUser = LoadUsersDataFromFile(UsersFileName);
    sUsers user;

    string UsernameEntered = ReadUserNameAndPass("Pleas Enter A UseerName : ");

    if (FindUserByUserName(UsernameEntered, user))
    {
        cout << "\n\n";
        PtintUser(user);
    } else {
        cout << "\n";
        cout << "User With UserName Not Found .\n"; 
    }
}
// End Print User With Same UserName Entered

void ShowMainManageUsersScreen() {
    system("cls");
    cout << "\n======================================================================\n";
    cout << "                         MAIN MANIGING USER SCREEN                       ";
    cout << "\n======================================================================\n";

    cout << "[1]-- List User. \n";
    cout << "[2]-- Add New User. \n";
    cout << "[3]-- Delete User. \n";
    cout << "[4]-- Update User. \n";
    cout << "[5]-- Find User. \n";
    cout << "[6]-- Main Menu. \n";

    cout << "\n======================================================================\n";
    cout << "                         MAIN MANIGING USER SCREEN                       ";
    cout << "\n======================================================================\n";
}

void MainManageUsersScreen() {

    if (!CheckAccessPermission(enMainMenueAccessability::pManageUsers))
    {
        ShowAccessDeniedMessage();
        ShowMainMenu();
        return;
    }

    enManageUsers Manageing;

    do
    {
        system("cls");
        ShowMainManageUsersScreen();
        Manageing = (enManageUsers)ReadNumber();

        switch (Manageing)
        {
        case enManageUsers::ListUsers:
            system("cls");
            PrintAllUsers();
            GoBackToManageUsersMenu();
            break;

        case enManageUsers::enAddNewUser:
            system("cls");
            AddUsers();
            GoBackToManageUsersMenu();
            break;

        case enManageUsers::DeletUser:
            system("cls");
            DeletUsersFromeFile();
            GoBackToManageUsersMenu();
            break;

        case enManageUsers::UpdateUser:
            system("cls");
            UpdateUserData();
            GoBackToManageUsersMenu();
            break;

        case enManageUsers::FindUser:
            system("cls");
            PrintUserWithSameUserName();
            GoBackToManageUsersMenu();
            break;
        
        case enManageUsers::MainMenuScreen:
            ShowMainMenu();
            break;
        
        }

    } while (Manageing != enManageUsers::MainMenuScreen);
}

// End Manage Users Screen 

// Start Go Again Function
inline void GoAgain() {
    cout << "\n\n Press any key to go back to Main Menu... \n";
    system("pause");
}
// End Go Again Function

void MainMenu() {

    enServTybe ServTybe;

    do
    {
        system("cls");
        ShowMainMenu();
        ServTybe = (enServTybe)ReadNumber();

        switch (ServTybe)
        {
        case enServTybe::ShowClaintList:
            PrintAllClaint();
            GoAgain();
            break;

        case enServTybe::AddNewClaintOption:
            AddClaints();
            GoAgain();
            break;

        case enServTybe::DeletClaint:
            DeletClaintFromeFile();
            GoAgain();
            break;

        case enServTybe::UbdateClaintInfo:
            UpdateClaintData();
            GoAgain();
            break;

        case enServTybe::FindClaint:
            PrintClaintWithSameAcountNumber();
            GoAgain();
            break;

        case enServTybe::Transactions:
            MainTransationsScreen();
            GoAgain();
            break;

        case enServTybe::ManageUsers:
            MainManageUsersScreen();
            GoAgain();
            break;

        case enServTybe::Logout:
            ShowEndScreen();
            // Login();
            break;
        }  

    } while (ServTybe != enServTybe::Logout);
}

// Start Login Page
bool CheckUsernameAndPassword(string UserNameEntered, string PaswwordEn, sUsers &User) {

    if (FindUserByUserNameAndPassword(UserNameEntered, PaswwordEn, User))
    {
        return true;
    }

    return false;
}

void Login() {
    sUsers user;
    bool LoginFailed = false;

    cout << "\n======================================================================\n";
    cout << "                                LOGIN SCREEN                            ";
    cout << "\n======================================================================\n";

    do {
        
        system("cls");
        cout << "\nEnter A Valid UserName And A Valid Password\n";
        string UserName = ReadUserNameAndPass("Enter a Username : ");
        string Password = ReadUserNameAndPass("Enter a Password : ");

        LoginFailed = !CheckUsernameAndPassword(UserName, Password, CurrentUser);
        if (LoginFailed)
            cout << "\nWrong Username or Password! Please try again.\n";

    } while (LoginFailed);

    MainMenu();
}
// End Login Page


int main() {

    while (true)
    {
        Login();
    }

    return 0;
}