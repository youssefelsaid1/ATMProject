#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip> // this library stored the std::setw

using namespace std;


struct sClient {
    string AccountNumber;
    string PinCode;
    double AccountBalance;
};


const string ClientsFile = "MyFile.txt";
enum enChoiceATM { eQuikWithdraw = 1, eNormalWithdraw = 2, eDeposit = 3, eCheckBalance = 4 , eLogOut = 5};
enum enQuickDraw { Ten = 1, Twenty = 2, Fifty = 3, Hunderd = 4, TwoHunderd = 5, FourHunderd = 6, SixHunderd = 7, EightHunderd = 8, Thouthend = 9, eexit = 10 };

void PerformATMTrasnsaction(sClient &Client, vector<sClient> &vClients);



void GoBackToMainMenue()
{
    cout << "\nPress Any Key To Go Back To Main Menue...\n";
    system("pause>0");
}


vector<string> SplitString(string S1, string Delim)
{
    vector<string> vString;
    string sWord;

    short pos = 0;

    while ((pos = S1.find(Delim)) != string::npos)
    {
        sWord = S1.substr(0, pos);

        if (sWord != "")
        {
            vString.push_back(sWord);
        }

        S1.erase(0, pos + Delim.length());
    }

    if (S1 != "")
    {
        vString.push_back(S1); // Add the last word
    }

    return vString;
}


sClient ConvertLineToRecord(string Line, string Seperator = "#//#")
{
    sClient Client;

    vector<string> vClientData = SplitString(Line, Seperator);

    if (vClientData.size() >= 2)
    {
        Client.AccountNumber = vClientData[0];
        Client.PinCode = vClientData[1];
        Client.AccountBalance = stod(vClientData[2]);
    }

    return Client;
}


vector<sClient> LoadClientsDataFromFile(string FileName)
{
    vector<sClient> vClients;

    fstream MyFile(FileName, ios::in); // Read Mode

    if (MyFile.is_open())
    {
        string Line;

        while (getline(MyFile, Line))
        {
            sClient Client = ConvertLineToRecord(Line);

            vClients.push_back(Client);
        }

        MyFile.close();
    }

    return vClients;
}

string ConvertRecordToLine(sClient Client, string Seperator)
{
    string fullSt;

    fullSt += Client.AccountNumber + Seperator;
    fullSt += Client.PinCode + Seperator;
    fullSt += to_string(Client.AccountBalance);

    return fullSt;
}


vector<string> CollectionLineData_Clients(vector<sClient> vClients)
{
    vector<string> clientData;
    string line;

    for (sClient& client : vClients)
    {
        line = ConvertRecordToLine(client, "#//#");
        clientData.push_back(line);
    }
    return clientData;
}


void SaveVectorToFile_ClientsFile(string fileName, vector<sClient> vClients)
{
    vector<string> vFileContent = CollectionLineData_Clients(vClients);
    fstream myFile;

    myFile.open(fileName, ios::out);

    if (myFile.is_open())
    {
        for (string& line : vFileContent)
        {
            myFile << line << endl;
        }
        myFile.close();
    }
}


sClient Login()
{
    sClient Client;
    cout << "\n--------------------------------------------------------------------\n";
    cout << "\t\t\tLogin Screen";
    cout << "\n--------------------------------------------------------------------\n";

    cout << "Enter User Name: ";
    cin >> Client.AccountNumber;
    cout << "Enter Password: ";
    cin >> Client.PinCode;

    return Client;
}


sClient FindClient(vector<sClient>& vClients)
{
    sClient C;
    bool NotValidClient = false;
    
    sClient InpLogin = Login();

    while (!NotValidClient)
    {

        for (sClient& Client : vClients)
        {
            if ((Client.AccountNumber == InpLogin.AccountNumber) && (Client.PinCode == InpLogin.PinCode))
            {
                C = Client;
                NotValidClient = true;
                return C;
            }
        }
        cout << "Invalied UserName/Password\n";
        system("pause>0");
        system("cls");
        InpLogin = Login();
    }
}

void ShowQuickWithdraw()
{
    system("cls");
    cout << "\n--------------------------------------------------------------------\n";
    cout << "\t\tQuik Withdraw Screen";
    cout << "\n--------------------------------------------------------------------\n";
    cout << "\t [1] 10  \t  [2] 20\n";
    cout << "\t [3] 50  \t  [4] 100\n";
    cout << "\t [5] 200 \t  [6] 400\n";
    cout << "\t [7] 600 \t  [8] 800\n";
    cout << "\t [9] 1000\t  [10] Exit\n";
    cout << "\n--------------------------------------------------------------------\n";
}

int CheckAmountBalance(sClient Client, int amount)
{
    while (Client.AccountBalance < amount)
    {
        cout << "\nAmount Exceeds The Balance, You Can Withdraw Up To: " << Client.AccountBalance << endl;
        cout << "\nPlease Enter Another Amount? ";
        cin >> amount;
    }
    return amount;
}


int ChooseenQuikdraw(int choose)
{
    int amount = 0;

    while (choose < 1 || choose>10)
    {
        system("cls");
        ShowQuickWithdraw();

        cout << "Invalid Choice Please Enter Another Choice? ";
        cin >> choose;
    }

    switch (enQuickDraw(choose))
    {
    case enQuickDraw::Ten:
        amount = 10;
        break;
    case enQuickDraw::Twenty:
        amount = 20;
        break;
    case enQuickDraw::Fifty:
        amount = 50;
        break;
    case enQuickDraw::Hunderd:
        amount = 100;
        break;
    case enQuickDraw::TwoHunderd:
        amount = 200;
        break;
    case enQuickDraw::FourHunderd:
        amount = 400;
        break;
    case enQuickDraw::SixHunderd:
        amount = 600;
        break;
    case enQuickDraw::EightHunderd:
        amount = 800;
        break;
    case enQuickDraw::Thouthend:
        amount = 1000;
        break;
    }


    return amount;
}

int QuikCheckAmountBalance(sClient &Client,vector<sClient>& vClients, int choose)
{
    if ((enQuickDraw)choose == enQuickDraw::eexit)
        PerformATMTrasnsaction(Client, vClients);

    int amount = ChooseenQuikdraw(choose);

    while (Client.AccountBalance < amount)
    {
        system("cls");
        ShowQuickWithdraw();

        cout << "\nAmount Exceeds The Balance, You Can Withdraw Up To: " << Client.AccountBalance << endl;
        cout << "\nPlease Enter Another choice? ";
        cin >> choose;
        amount = ChooseenQuikdraw(choose);
    }
    return amount;
}


void QuikWithdraw(sClient &Client,vector<sClient> &vClients)
{
    int amount = 0;
    short choose;
    bool Correct = false;
    char Choice;

    ShowQuickWithdraw();

    for (sClient& vClient : vClients)
    {
        if (vClient.AccountNumber == Client.AccountNumber)
            Client.AccountBalance = vClient.AccountBalance;
    }


    cout << "Your Balance is: " << Client.AccountBalance ;
    cout << "\n--------------------------------------------------------------------\n";
    cout << "Choose What to Withdraw from [1:10]? ";
    cin >> choose;
    cout << "\n\nAre You Sure You Want Perform This Transaction? Y/N: ";
    cin >> Choice;
    Choice = tolower(Choice);

    if (Choice == 'y')
    {
        Client.AccountBalance -= QuikCheckAmountBalance(Client, vClients, choose);

        for (sClient& vClient : vClients)
        {
            if (vClient.AccountNumber == Client.AccountNumber)
                vClient.AccountBalance = Client.AccountBalance;
        }

        cout << "Done Successfully. Now Balance is: " << Client.AccountBalance << endl;
        SaveVectorToFile_ClientsFile(ClientsFile, vClients);
        GoBackToMainMenue();
    }
    else
        PerformATMTrasnsaction(Client, vClients);

}



void NormalWithdraw(sClient &Client, vector<sClient> &vClients)
{
    int amount = 0;
    bool Correct = false;
    char Choice;

    system("cls");
    cout << "\n--------------------------------------------------------------------\n";
    cout << "\t\tNormal Withdraw Screen";
    cout << "\n--------------------------------------------------------------------\n";

    while (!Correct)
    {
        cout << "\nEnter an Amount Multiple of 5's: ";
        cin >> amount;
        if (amount % 5 == 0) Correct = true;
    }


    cout << "\n\nAre You Sure You Want Perform This Transaction? Y/N: ";
    cin >> Choice;
    Choice = tolower(Choice);
    if (Choice == 'y')
    {
        amount = CheckAmountBalance(Client, amount);
        Client.AccountBalance -= amount;
    }
    else PerformATMTrasnsaction(Client, vClients);




    cout << "Done Successfully. Now Balance is: " << Client.AccountBalance << endl;
    for (sClient& vClient : vClients)
    {
        if (vClient.AccountNumber == Client.AccountNumber)
            vClient.AccountBalance = Client.AccountBalance;
    }
    SaveVectorToFile_ClientsFile(ClientsFile, vClients);
    GoBackToMainMenue();
}

void DepositAmount(sClient& Client, vector<sClient>& vClients)
{
    int amount = 0;
    char Choice = 'n';

    system("cls");
    cout << "\n--------------------------------------------------------------------\n";
    cout << "\t\tDeposit Screen";
    cout << "\n--------------------------------------------------------------------\n";
    cout << "\nEnter a Positive Deposit Amount? ";
    cin >> amount;


    cout << "\n\nAre You Sure You Want Perform This Transaction? Y/N: ";
    cin >> Choice;
    Choice = tolower(Choice);
    if (Choice == 'y')
        Client.AccountBalance += amount;

    else PerformATMTrasnsaction(Client, vClients);

    cout << "\nDone Successfully. Now Balance is: " << Client.AccountBalance << endl;
    for (sClient& vClient : vClients)
    {
        if (vClient.AccountNumber == Client.AccountNumber)
            vClient.AccountBalance = Client.AccountBalance;
    }
    SaveVectorToFile_ClientsFile(ClientsFile, vClients);
    GoBackToMainMenue();

}


void CheckBalance(sClient &Client,vector<sClient> &vClients)
{
    system("cls");
    cout << "\n--------------------------------------------------------------------\n";
    cout << "\t\tCheck Balance Screen";
    cout << "\n--------------------------------------------------------------------\n";
    for (sClient& vClient : vClients)
    {
        if (vClient.AccountNumber == Client.AccountNumber)
            Client.AccountBalance = vClient.AccountBalance;
    }
    cout << "\nYour Balance is: " << Client.AccountBalance << endl;
    GoBackToMainMenue();
}

void ATMMainMenue()
{
    system("cls");
    cout << "\n--------------------------------------------------------------------\n";
    cout << "\t\tATM Main Menue";
    cout << "\n--------------------------------------------------------------------\n";
    cout << "\t [1] Quik Withdraw. \n";
    cout << "\t [2] Normal Withdraw. \n";
    cout << "\t [3] Deposit. \n";
    cout << "\t [4] Check Balance. \n";
    cout << "\t [5] Log Out. \n";
    cout << "--------------------------------------------------------------------\n";
}

enChoiceATM ChoiceATM()
{
    int choice = 0;
    while (choice < 1 || choice > 5)
    {
        cout << "Choose What Do You Want To Do? [1:5] ";
        cin >> choice;
    }
    return (enChoiceATM)choice;
}


void PerformATMTrasnsaction(sClient &Client,vector<sClient> &vClients)
{
    while(true)
    {
        ATMMainMenue();
        switch (ChoiceATM())
        {
        case enChoiceATM::eQuikWithdraw:
            QuikWithdraw(Client, vClients);
            break;
        case enChoiceATM::eCheckBalance:
            CheckBalance(Client,vClients);
            break;
        case enChoiceATM::eNormalWithdraw:
            NormalWithdraw(Client, vClients);
            break;
        case enChoiceATM::eDeposit:
            DepositAmount(Client, vClients);
            break;
        case enChoiceATM::eLogOut:
            system("cls");
            Client = FindClient(vClients);
            break;
        }
    }
}

int main()
{
    vector<sClient> vClients = LoadClientsDataFromFile(ClientsFile);
    sClient Client = FindClient(vClients);
    PerformATMTrasnsaction(Client, vClients);
}

