
#include <iostream>
#include<cstdio>
#include<string>
#include<fstream>
#include<vector>
#include<cctype>
#include<iomanip>
#include<cmath>

using namespace std;

string BankClientsFile = "BankClientsFile.txt";

enum enChoice {
    ShowClientList = 1,
    AddNewClient = 2,
    DeleteClient = 3,
    UpdateClientInfo = 4,
    FindClient = 5,
    Transactions = 6,
    Exit = 7
};
enum enTransactionSelection {
    Deposit = 1,
    Withdraw = 2,
    TotalAmount = 3,
    MainMenu = 4
};
struct stClientData {
    string accountNumber;
    string clientName;
    string PINcode;
    string phoneNumber;
    float balance;
    bool markAsExist = false;
    bool markToUpdate = false;
    bool markToDelete = false;
};

void printClients(string clientsFile);
void printClientsMainScreen(vector<stClientData> vClients);


string readAccountNumber()
{
    string accountNumber;
    cout << "\nEnter the account number : ";
    getline(cin>>ws, accountNumber);

    return accountNumber;
}
char readChar(string message)
{
    
    char answer = ' ';

    cout << message;
    cin >> answer;
    
    return answer;
}
short readNumber(string message)
{
   int number = 0;
    
   cout << message;

    while (true)
    {
        cin >> number;

        if ( number > 0 && cin.peek() == '\n')
        {
            cin.ignore();
            return number;
        }
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << message;
        
    }

    //return number;
}
float readfloatNumber(string message)
{
    float number;

    cout << message;

    while (true)
    {
        cin >> number;

        if (number > 0 && cin.peek() == '\n')
        {
            cin.ignore();
            return number;
        }

        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << message;

    }



}
void showInScreen(string message)
{
    system("cls");
    cout << "\n==========================================================================\n";
    cout << setw(30) << right << message;
    cout << "\n==========================================================================\n";

}
 

stClientData readClientInfo()
{
    stClientData client;
    cout << "Enter the account number : ";
    getline(cin >> ws, client.accountNumber);
    cout << "Enter nmae : ";
    getline(cin, client.clientName);
    cout << "Enter PIN code : ";
    getline(cin, client.PINcode);
    cout << "Enter phone number : ";
    getline(cin, client.phoneNumber);
    
    client.balance = readfloatNumber("Enter balance : ");
    
    return client;
}
stClientData updateClientInfo(string accountNumber)
{
    stClientData client;
    client.accountNumber = accountNumber;
    cout << "Enter nmae : ";
    getline(cin>>ws, client.clientName);
    cout << "Enter PIN code : ";
    getline(cin, client.PINcode);
    cout << "Enter phone number : ";
    getline(cin, client.phoneNumber);
    cout << "Enter balance : ";
    cin >> client.balance;

    return client;
}

vector<string> splitString(string S1, string delim = "#//#")
{
    vector<string> vClients;
    string S2 = "";
    int pos = 0;

    while ((pos = S1.find(delim)) != string::npos)
    {
        S2 = S1.substr(0, pos);
       if (S2 != " ")
        {
           vClients.push_back(S2);
        }
       S1.erase(0, pos + delim.length());  
    }

    if (S1 != " ")
    {
        vClients.push_back(S1);
    }

    return vClients;
}
stClientData convertLineToRecord(string S1 , string delim = "#//#")
{
    stClientData stClient;
    vector<string> vClient;
    vClient = splitString(S1, delim);

    stClient.accountNumber = vClient[0];
    stClient.clientName = vClient[1];
    stClient.PINcode = vClient[2];
    stClient.phoneNumber = vClient[3];
    stClient.balance = std::stof(vClient[4]);

    return stClient;

}
string convertRecordToLine(stClientData client , string delim = "#//#")
{
    string S1 ;

    S1 += client.accountNumber + delim;
    S1 += client.clientName + delim;
    S1 += client.PINcode + delim;
    S1 += client.phoneNumber + delim;
    S1 += to_string(client.balance ) ;

    return S1;
}

void updateClientInFile(vector<stClientData>& vClients)
{

    fstream MyFile;
    MyFile.open(BankClientsFile, ios::out);

    if (MyFile.is_open())
    {
        for (stClientData& data : vClients)
        {
            MyFile << convertRecordToLine(data) << endl;

        }

        MyFile.close();
    }
    else
    {
        cout << "\nCan not open the file...\n";
    }

}
void addNewClientToFile(vector<stClientData>& vClients)
{
    fstream MyFile;
    MyFile.open(BankClientsFile, ios::out | ios::app);

    if (MyFile.is_open())
    {
        for (stClientData& data : vClients)
        {
            MyFile << convertRecordToLine(data) << endl;

        }

        MyFile.close();
    }
    else
    {
        cout << "\nCan not open the file...\n";
    }
}
vector<stClientData> readDataFromFile(string clientsFile)
{
    vector<stClientData> vClient;
    fstream MyFile;
    MyFile.open(clientsFile, ios::in);

    if (MyFile.is_open())
    {
        string line;
        stClientData client;

        while(getline(MyFile, line))
        {
            client = convertLineToRecord(line);

            vClient.push_back(client);

        }

        MyFile.close();

    }
    else
    {
        cout << "\n can not open the file\n";
    }

    return vClient;

}

bool isTheAccountNumberExist(vector<stClientData> vClients , stClientData & stClient ,string accountNumber)
{
    for (stClientData& client : vClients)
    {
        if (client.accountNumber == accountNumber)
        {
            stClient = client ;
            return true;
        }
    }

    return false;
}

void showClientInfo(stClientData &client)
{
    cout << "\nThe following are client's details : ";
    cout << "\n-------------------------------------------------------\n";
    cout << "Account number : " << client.accountNumber << endl;
    cout << "Client name : " << client.clientName << endl;
    cout << "PIN code : " << client.PINcode << endl;
    cout << "Phone number : " << client.phoneNumber << endl;
    cout << "Balance : " << client.balance << endl;
    cout << "-------------------------------------------------------\n";

}
void ClientAccountDeleted(string accountNumber,string &fileName)
{
     
        vector<stClientData>vClients = readDataFromFile(fileName);
        vector<stClientData>vNewClients;
            fstream MyFile;
            MyFile.open(fileName, ios::out);

            string line;

            if (MyFile.is_open())
            {
                for (stClientData& data : vClients)
                {
                    if (data.accountNumber != accountNumber)
                    {
                        vNewClients.push_back(data);
                    }
                }

                MyFile.close();

                updateClientInFile(vNewClients);
            }
            else
            {
                cout << "\nCan not open the file...\n";
            }
}
void deleteClientAccount(string& fileName)
{
            showInScreen("Delete Client Menu");
     
    vector<stClientData>vClients = readDataFromFile(fileName);
    stClientData stClient;

    string accountNumber = readAccountNumber();
    char answer = 'n';


    if (isTheAccountNumberExist(vClients, stClient, accountNumber))
    {
        showClientInfo(stClient);

        cout << "\nDo you want to delete the account (Y/y) : ";
        cin >> answer;

        if (answer == 'Y' || answer == 'y')
        {
            ClientAccountDeleted(accountNumber, fileName);
             
            cout << "\nAccount deleted successfully\n";
        }
        else
            {
                cout << "\nAccount has not been deleted\n";
            }
    }

    else
    {
        cout << "\nClient with account number (" << accountNumber << ") not found\n";
    }
}
 

stClientData updateClinetInfo(string accountNumber)
{
    stClientData client;

    client.accountNumber = accountNumber;

    cout << "Enter name : ";
    getline(cin>>ws, client.clientName);
    cout << "Enter PIN code : ";
    getline(cin, client.PINcode);
    cout << "Enter phone number : ";
    getline(cin, client.phoneNumber);
    
    client.balance = readfloatNumber("Enter balance : ");

    return client;

}
void updateClientAccount(string &fileName)
{
      showInScreen("Update Client Menu");

    string accountNumber = readAccountNumber();
    char answer = 'n';

    vector<stClientData>vClients = readDataFromFile(fileName);
    vector<stClientData>newClientsV;
    stClientData stClient;

    if (isTheAccountNumberExist(vClients, stClient, accountNumber))
    {

        showClientInfo(stClient);

        answer = readChar("\nDo you want to update this account (Y/y) :");
        
        if (answer == 'Y' || answer == 'y')
        {

            for (stClientData& data : vClients)
            {
                if (data.accountNumber == accountNumber)
                {
                    data = updateClinetInfo(accountNumber);
                    break;

                }
                 
            }

            updateClientInFile(vClients);

            cout << "\nAccount updated successfully\n";

        }
        else
        {
            cout << "\nAccount has not been updated\n";
        }

    }
    else
    {
        cout << "\nClient with account number ("<<accountNumber<<") not found \n";
    }

}
void clientAddedsuccessfully(string accountNumber, string& fileName)
{
    stClientData client;
    vector<stClientData>vNewClients;
    client = updateClientInfo(accountNumber);
    vNewClients.push_back(client);
    addNewClientToFile(vNewClients);

}

void accountDoesNotExist(string accountNumber, string& fileName)
{

    char answer = 'n';

    vector<stClientData> vClients = readDataFromFile(fileName);
    stClientData stClient;


    clientAddedsuccessfully(accountNumber, fileName);
    vClients = readDataFromFile(fileName);

    answer = readChar("Client added successfully, do you want to add more clients (Y/y) : ");

    while (answer == 'Y' || answer == 'y')
    {
        accountNumber = readAccountNumber();


        if (isTheAccountNumberExist(vClients, stClient, accountNumber) == false)
        {

            clientAddedsuccessfully(accountNumber, fileName);
            vClients = readDataFromFile(fileName);

            answer = readChar("Client added successfully, do you want to add more clients (Y/y) : ");

        }
        else
        {
            cout << "\n Client with account number (" << accountNumber << ") already exist, ";
            answer = readChar("do you want to try another one (Y/y) : ");
        }
    }

}
void accountIsExist(string accountNumber, string &fileName)
{
    char answer = 'n';
    vector<stClientData> vClients = readDataFromFile(fileName);
    stClientData stClient;

    cout << "\n Client with account number (" << accountNumber << ") already exist, ";
    answer = readChar("do you want to try another one (Y/y) : ");


    while (answer == 'Y' || answer == 'y')
    {
        accountNumber = readAccountNumber();

        if (isTheAccountNumberExist(vClients, stClient, accountNumber) == false)
        {

            clientAddedsuccessfully(accountNumber, fileName);
            vClients = readDataFromFile(fileName);
            answer = readChar("Client added successfully, do you want to add more clients (Y/y) : ");
        }
        else
        {
            cout << "\n Client with account number (" << accountNumber << ") already exist, ";
            answer = readChar("do you want to try another one (Y/y) : ");
        }
    }
}
void addNewClient(string &clientsFile)
{
    showInScreen("Add New Client Menu");

    char answer = 'n';
    string accountNumber = readAccountNumber();


    vector<stClientData> vClients = readDataFromFile(clientsFile);
    stClientData stClient;


    if ( isTheAccountNumberExist(vClients, stClient, accountNumber) )
    {
        accountIsExist(accountNumber, clientsFile);
         
    }

    else
    {
        accountDoesNotExist(accountNumber, clientsFile);
       
    }

}
 

bool amountDepositSuccessfully(string accountNumber , stClientData &client)
{
    vector<stClientData>vClients = readDataFromFile(BankClientsFile);

    float depositAmount = 0;
    depositAmount = readfloatNumber("Please enter deposit amount : ");


    if (toupper(readChar("\nAre you sure you want to deposit the amoun...? : ")) == 'Y')
    {

        for (stClientData& data : vClients)
        {
            if (data.accountNumber == accountNumber)
            {
                data.balance += depositAmount;
                client.balance = data.balance;
                break;
            }
        }


        updateClientInFile(vClients);
        return true;
    }
    else
    {
        return false;
    }

}
void depositAmount()
{
                 system("cls");

          showInScreen("Deposit Main Menu Screen");

    vector<stClientData>vClients = readDataFromFile(BankClientsFile);
    stClientData stClient;

    string accountNumber = readAccountNumber();

     

    if (isTheAccountNumberExist(vClients, stClient, accountNumber))
    {
        showClientInfo(stClient);

        if (amountDepositSuccessfully(accountNumber, stClient))
        {
            cout << "\nDeposit amount successfully, new amount is : "<< stClient.balance<<"$ "<<endl;
        }
        else
        {
            cout << "\nAmount has not been deposit\n";
        }

    }
    else
    {
        cout << "\nClient with account number (" << accountNumber << ") not found..." << endl;
    }
     


}

bool amountWithdrawSuccessfully(string accountNumber)
{
    vector<stClientData>vClients = readDataFromFile(BankClientsFile);
    stClientData client;

    float withdrawamount = 0;
    

    for (stClientData& data : vClients)
    {
        if (data.accountNumber == accountNumber)
        {
            client.balance = data.balance;
            break;
        }
    }

    cout << "Please enter withdraw amount : ";

    while (true)
    {
        cin >> withdrawamount;

        if (withdrawamount <= client.balance && cin.peek() == '\n')
        {
            cin.ignore();
            break;
        }

        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "please withdraw amount should be greater than 0 or equal to ("<<client.balance<<" ) : ";
        cin >> withdrawamount;
    }


    if (toupper(readChar("\nAre you sure you want to withdraw the amoun...? : ")) == 'Y')
    {

        for (stClientData& data : vClients)
        {
            if (data.accountNumber == accountNumber)
            {
                data.balance -= withdrawamount;
                break;
            }
        }


        updateClientInFile(vClients);
        return true;
    }
    else
    {
        return false;
    }

}
void withdrawAmount()
{
    showInScreen("Withdraw Main Menu Screen");

    vector<stClientData>vClients = readDataFromFile(BankClientsFile);
    stClientData stClient;

    string accountNumber = readAccountNumber();



    if (isTheAccountNumberExist(vClients, stClient, accountNumber))
    {
        showClientInfo(stClient);

        if (amountWithdrawSuccessfully(accountNumber))
        {
            cout << "\nWithdraw amount successfully\n";
        }
        else
        {
            cout << "\nAmount has not been withdraw\n";
        }

    }
    else
    {
        cout << "\nClient with account number (" << accountNumber << ") not found..." << endl;
    }



}

void totalBalances()
{
    float total_balance = 0;

    vector<stClientData>vClients = readDataFromFile(BankClientsFile);

          printClients(BankClientsFile);

          for (stClientData& data : vClients)
          {
              total_balance += data.balance;
          }

          cout << "\n" << setw(55) << right << "Total Balances = " << total_balance << endl;
}

void goTotransactionMainScreen()
{
    showInScreen("Transactions Main Menu Screen");

    cout << "[1] Deposit\n";
    cout << "[2] Withdraw\n";
    cout << "[3] Total Amount\n";
    cout << "[4] Main Menu\n";
    cout << "========================================================\n";

}
void pressAnyKeyToGoToMainMenu()
{
    cout << "\nPress any key to go to main menu...";
    system("pause>0");

}

void Transaction()
{
    int answer = 0;

    do {

        //system("cls");
        goTotransactionMainScreen();

        answer = readNumber("Choose what do you want to do [ 1 to 4 ] : ");

        switch (enTransactionSelection(answer))
        {

        case enTransactionSelection::Deposit :
            depositAmount();
            pressAnyKeyToGoToMainMenu();
            break; 

        case enTransactionSelection::Withdraw :
            system("cls");
            withdrawAmount();
            pressAnyKeyToGoToMainMenu();
            break;

        case enTransactionSelection::TotalAmount :
            system("cls");
            totalBalances();
            pressAnyKeyToGoToMainMenu();
            break;

        }



    } while ( answer > 0 && answer < 4 );

}


void findClient(string clientsFile)
{
    showInScreen("Find Client Menu");

    string accountNumber = readAccountNumber();
    vector<stClientData>vClients = readDataFromFile(clientsFile);
    stClientData stClient;

    if (isTheAccountNumberExist(vClients, stClient, accountNumber))
    {
        showClientInfo(stClient);
    }
    else
    {
        cout << "\nClient with account number (" << accountNumber << ") does not exist...\n";
    }


}

 
void printClientsMainScreen(vector<stClientData> vClients)
{

    cout <<"\n"<<setw(35) << right << "Client List (" << vClients.size() << ") client(s)" << endl;
    cout << "_____________________________________________________________________________________________________" << endl ;
    cout << "| " << setw(15) << left << "Account Number";
    cout << "| " << setw(20) << left << "Client Name";
    cout << "| " << setw(15) << left << "PIN Code";
    cout << "| " << setw(20) << left << "Phone number";
    cout << "| " << setw(10) << left << "Balance";
    cout << "\n_____________________________________________________________________________________________________" << endl ;



}
void printClients(string clientsFile)
{
    system("cls");

    vector<stClientData>vClients = readDataFromFile(clientsFile);

    printClientsMainScreen(vClients);

    for (stClientData& data : vClients)
    {
        cout << "| " << setw(15) << left << data.accountNumber;
        cout << "| " << setw(20) << left << data.clientName;
        cout << "| " << setw(15) << left << data.PINcode;
        cout << "| " << setw(20) << left << data.phoneNumber;
        cout << "| " << setw(15) << left << data.balance << endl;
    }

    cout << "______________________________________________________________________________________________________\n";
}

void showMainScreen()
{
    system("cls");
    cout << "\n==========================================================\n";
    cout << setw(28) << right << "Main Menu"  << endl ;
    cout << "==========================================================\n";
    cout << "[1] Show Client List." << endl;
    cout << "[2] Add New Client." << endl;
    cout << "[3] Delete Client." << endl;
    cout << "[4] Update Client Info." << endl;
    cout << "[5] Find Client." << endl;
    cout << "[6] Transactions." << endl;
    cout << "[7] Exit."  ;
    cout << "\n==========================================================\n";

}
void startTheProgram()
{

    int answer = 0;


    do {

        showMainScreen();
        answer = readNumber("Choose what do you want to do ? [ 1 to 7 ] : ");

        switch (answer)
        {
           case enChoice::ShowClientList :
               printClients(BankClientsFile);
               pressAnyKeyToGoToMainMenu();
               break;

           case enChoice::AddNewClient :
               addNewClient(BankClientsFile);
               pressAnyKeyToGoToMainMenu();
               break;

           case enChoice::DeleteClient :
               deleteClientAccount(BankClientsFile);
               pressAnyKeyToGoToMainMenu();
               break;

           case enChoice::UpdateClientInfo :
               updateClientAccount(BankClientsFile);
               pressAnyKeyToGoToMainMenu();
               break;

           case enChoice::FindClient :
               findClient(BankClientsFile);
               pressAnyKeyToGoToMainMenu();
               break;

           case enChoice::Transactions :
               Transaction();
               pressAnyKeyToGoToMainMenu();
               break;

           case enChoice::Exit :
               cout << "\nThank you for using our application, see you soon...\n";
               system("pause>0");
               break;
        }


    } while (answer > 0 && answer < 7 );

    
}



int main()
{

    startTheProgram();
    //readfloatNumber("enter number : ");
     
    

}

 