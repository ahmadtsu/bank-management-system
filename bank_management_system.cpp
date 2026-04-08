#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include "ReadAndPrint.h"
using namespace std;
using namespace ReadAndPrint;

const string ClientsFile = "new_clients_data.txt";

enum enUserChoices { ShowList = 1, AddClient, DeleteClient, UpdateClient, FindClient, Transactions,Exit };

enum enTransactionsUserChoices { Deposit = 1, Withdraw, TotalBalances, MainMenu};

struct stClientData
{
	string AccountNumber;
	string PinCode;
	string Name;
	string PhoneNumber;
	double AccountBalance;
	bool MarkForDelete = false;
};

/******************************************************************************
 *                             UTILITY FUNCTIONS                              *
 ******************************************************************************/

int ReadNumberInRange(short From, short To, string message)
{
	int number;
	do {
		number = ReadAndPrint::ReadPositiveNumber(message);
	} while (number < From || number > To);

	return number;
}

string ReadAString(string message)
{
	string input = "";
	cout << message << endl;
	getline(cin >> ws, input);

	return input;
}


/******************************************************************************
 *                          SPECALIZED UTILITY FUNCTIONS                      *
 ******************************************************************************/
vector<string> Split(string S1, string delim)
{
	vector<string> tokens;

	size_t pos = 0;
	string sWord;
	while ((pos = S1.find(delim)) != string::npos)
	{
		sWord = S1.substr(0, pos);

		if (sWord != "")
			tokens.push_back(sWord);

		S1.erase(0, pos + delim.length());
	}
	if (S1 != "")
		tokens.push_back(S1);

	return tokens;
}

vector<string> LoadDataFromFile(string FileName)
{
	fstream MyFile;
	MyFile.open(FileName, ios::in);
	string line;
	vector <string> vFileContent;

	if (MyFile.is_open())
	{
		while (getline(MyFile, line))
		{
			vFileContent.push_back(line);
		}
		MyFile.close();
	}
	return vFileContent;
}

stClientData LineToRecord(string LineOfStrings, string Seperator = "#//#")
{
	stClientData Client;
	vector<string> vRecord;
	vRecord = Split(LineOfStrings, Seperator);


	Client.AccountNumber = vRecord.at(0);
	Client.PinCode = vRecord.at(1);
	Client.Name = vRecord.at(2);
	Client.PhoneNumber = vRecord.at(3);
	Client.AccountBalance = stod(vRecord.at(4));

	return Client;
}

vector<stClientData> RecordsFromLines(string FileName)
{
	vector<string> vFileContent = LoadDataFromFile(FileName);
	vector<stClientData> vClientsData;


	for (string& line : vFileContent)
	{
		vClientsData.push_back(LineToRecord(line));
	}

	return vClientsData;
}

void  PrintClientRecordInAList(stClientData Client)
{
	cout << setfill(' ');
	cout << left << "| " << setw(15) << Client.AccountNumber;
	cout << "| " << setw(9) << Client.PinCode;
	cout << "| " << setw(43) << Client.Name;
	cout << "| " << setw(14) << Client.PhoneNumber;
	cout << "| " << Client.AccountBalance << endl;
}

void PrintClientRecord(stClientData Client)
{
	cout << "The following are the client details:\n";
	cout << setfill('-') << setw(50) << ' ' << endl;

	cout << "Account Number: " << Client.AccountNumber << endl;
	cout << "Pin Code: " << Client.PinCode << endl;
	cout << "Name: " << Client.Name << endl;
	cout << "Phone: " << Client.PhoneNumber << endl;
	cout << "Account Balance: " << Client.AccountBalance << endl;

	cout << setfill('-') << setw(50) << ' ' << endl;
}

string RecordToLine(stClientData Client, string Seperator = "#//#")
{
	string LineOfStrings = "";

	LineOfStrings += Client.AccountNumber + Seperator;
	LineOfStrings += Client.PinCode + Seperator;
	LineOfStrings += Client.Name + Seperator;
	LineOfStrings += Client.PhoneNumber + Seperator;
	LineOfStrings += to_string(Client.AccountBalance);

	return LineOfStrings;
}

void PrintAHeader(string message)
{
	cout << setfill('-') << setw(50) << ' ' << endl;
	cout << setw(16) << setfill(' ') << ' ' << message << endl;
	cout << setfill('-') << setw(50) << ' ' << endl;
}

vector<stClientData> LoadClientsDataFromFile(string FileName)
{
	fstream MyFile;
	MyFile.open(FileName, ios::in);
	vector<stClientData> vClientsData;

	if (MyFile.is_open())
	{
		string Line;
		stClientData Client;
		while (getline(MyFile, Line))
		{
			Client = LineToRecord(Line);
			vClientsData.push_back(Client);
		}

		MyFile.close();
	}
	return vClientsData;
}

bool FindAUser(string AccountNumber, string FileName, stClientData& Client)
{
	vector<stClientData> vClients = LoadClientsDataFromFile(FileName);
	for (stClientData& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}

string ReadClientAccountNumber()
{
	string AccountNumber;
	AccountNumber = ReadAString("Please enter the account number: ");

	return AccountNumber;
}

void VectorToFile(vector<stClientData> vClientsData, string FileName)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);
	string Line;

	if (MyFile.is_open())
	{
		for (stClientData Client : vClientsData)
		{
			if (!Client.MarkForDelete)
			{
				Line = RecordToLine(Client);
				MyFile << Line << endl;
			}
		}
		MyFile.close();
	}
}

bool UpdateClientInFile(stClientData& Client)
{
	vector<stClientData> vClients = LoadClientsDataFromFile(ClientsFile);

	for (stClientData& C : vClients)
	{
		if (C.AccountNumber == Client.AccountNumber)
		{
			C = Client;

			VectorToFile(vClients, ClientsFile);
			return true;
		}
	}
	return false;
}

void AdjustAccountBalance(stClientData& Client, double ammount)
{
	Client.AccountBalance += ammount;
}

stClientData GetClient()
{
	string AccountNumber;

	AccountNumber = ReadClientAccountNumber();

	stClientData Client;
	while (!FindAUser(AccountNumber, ClientsFile, Client))
	{
		cout << "Client with Account Number [" << AccountNumber << "] does not exist.\n";
		AccountNumber = ReadClientAccountNumber();
	}

	return Client;
}

void PrintMenuHeader(string message)
{
	cout << setfill('=') << setw(50) << ' ' << endl;
	cout << setw(16) << setfill(' ') << ' ' << message << endl;
	cout << setfill('=') << setw(50) << ' ' << endl;
}
bool GetConfirmation(string message)
{
	char Confirmation = '0';
	cout << message;
	cin >> Confirmation;
	while (tolower(Confirmation) != 'y' && tolower(Confirmation) != 'n')
	{
		cout << "Invalid Input Please Enter (y/n)";
		cin >> Confirmation;
	}

	return tolower(Confirmation) == 'y';
}

void GoBackToMainMenu()
{
	cout << "\n\nPress any key to go back to the main menu......";
	system("pause>nul");
}
//##########################################################
//SECTION : Showing Client List
//##########################################################
void PrintTheHeader()
{
	char lineChar = (char)196;
	cout << setw(100) << setfill(lineChar) << "" << endl << endl;
	cout << setfill(' ') << left << "| Account Number " << "| Pin Code " << setw(45) << "| Client Name " << setw(15) << "| Phone" << " | Balance" << endl;
	cout << endl << setw(100) << setfill(lineChar) << "" << endl;
}

void PrintTheFooter()
{
	char lineChar = (char)196;
	cout << endl << setw(100) << setfill(lineChar) << "" << endl;
}

void PrintClientsData(string FileName)
{
	system("cls");
	vector<stClientData> vClientsData;
	vClientsData = RecordsFromLines(FileName);
	cout << setw(35) << setfill(' ') << ' ' << "Client List (" << vClientsData.size() << ") Client(s)." << endl;
	PrintTheHeader();

	for (stClientData Record : vClientsData)
	{
		PrintClientRecordInAList(Record);
	}

	PrintTheFooter();
}

//##########################################################
//SECTION : Adding A New Client
//##########################################################
bool CheckIfClientExist(string AccountNumber)
{
	vector<stClientData> vClients;
	vClients = RecordsFromLines(ClientsFile);
	for (stClientData& Client : vClients)
	{
		if (Client.AccountNumber == AccountNumber)
		{
			return true;
		}
	}
	return false;
}

stClientData ReadClient()
{
	stClientData NewClient;
	string AccountNumber;

	cout << "Enter Account Number: ";
	getline(cin >> ws, AccountNumber);

	while (CheckIfClientExist(AccountNumber))
	{
		cout << "Client With Account Number [" << AccountNumber << "] Already Exists, enter another account number: ";
		getline(cin >> ws, AccountNumber);
	}
	NewClient.AccountNumber = AccountNumber;

	cout << "Enter  PinCode: ";
	getline(cin, NewClient.PinCode);

	cout << "Enter Name: ";
	getline(cin, NewClient.Name);

	cout << "Enter  Phone: ";
	getline(cin, NewClient.PhoneNumber);

	cout << "Enter Account Balance: ";
	cin >> NewClient.AccountBalance;

	return NewClient;
}

void SaveLineToFile(string FileName, string line)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);

	if (MyFile.is_open())
	{
		MyFile << line << endl;
		MyFile.close();
	}
}

void AddNewClient()
{
	stClientData tempClient;

	tempClient = ReadClient();
	SaveLineToFile("new_clients_data.txt", RecordToLine(tempClient));
}

void AddClients()
{
	PrintAHeader("Add Clients Screen");
	char AddMore = 'Y';

	do
	{
		system("cls");
		cout << "Adding a new client\n\n";
		AddNewClient();

		cout << "\nClient Added successfully, do you wanna add more clients (y)/(n)" << endl;
		cin >> AddMore;
		cin.ignore();

	} while (toupper(AddMore) == 'Y');
}


//##########################################################
//SECTION : Deleting A Client
//##########################################################
void MarkForDelete(string AccountNumber, vector<stClientData>& vClients)
{
	for (stClientData& Client : vClients)
	{
		if (Client.AccountNumber == AccountNumber)
		{
			Client.MarkForDelete = true;
			return;
		}
	}
}

char GetDeleteChoice(string message)
{
	cout << message;

	char DeleteChoice;
	cin >> DeleteChoice;
	cin.ignore();
	while (tolower(DeleteChoice) != 'y' && tolower(DeleteChoice) != 'n')
	{
		cout << "Invalid Input Please Enter A Valid Letter (y/n) ";
		cin >> DeleteChoice;
	}
	return DeleteChoice;
}

void FindAndDeleteUser(string AccountNumeber)
{
	stClientData Client;
	if (!FindAUser(AccountNumeber, ClientsFile, Client))
	{
		cout << "Client Not Found!\n";
		return;
	}


	PrintClientRecord(Client);

	char DeleteChoice = GetDeleteChoice("Are you sure you want to delete this client (y/n)! ");
	if (tolower(DeleteChoice) == 'y')
	{
		vector<stClientData> vClients = LoadClientsDataFromFile(ClientsFile);
		MarkForDelete(AccountNumeber, vClients);
		VectorToFile(vClients, ClientsFile);
		cout << "Client deleted successfully!\n";
	}

}

void DeleteAClient()
{
	system("cls");
	PrintAHeader("Delete Client Screen");
	FindAndDeleteUser(ReadClientAccountNumber());
}

//##########################################################
//SECTION : Updating Client Info
//##########################################################
char GetUpdateChoice(string message)
{
	cout << message;

	char UpdateChoice;
	cin >> UpdateChoice;
	cin.ignore();
	while (tolower(UpdateChoice) != 'y' && tolower(UpdateChoice) != 'n')
	{
		cout << "Invalid Input Please Enter A Valid Letter (y/n) ";
		cin >> UpdateChoice;
	}
	return UpdateChoice;
}

stClientData ChangeClientRecord(string AccountNumber)
{
	stClientData NewClient;

	NewClient.AccountNumber = AccountNumber;

	cout << "Enter  PinCode: ";
	getline(cin, NewClient.PinCode);

	cout << "Enter Name: ";
	getline(cin, NewClient.Name);

	cout << "Enter  Phone: ";
	getline(cin, NewClient.PhoneNumber);

	cout << "Enter Account Balance: ";
	cin >> NewClient.AccountBalance;

	return NewClient;
}

bool FindAndUpdateUser(string AccountNumber)
{
	stClientData Client;
	if (!FindAUser(AccountNumber, ClientsFile, Client))
	{
		cout << "Client Not Found!\n";
		return false;
	}

	PrintClientRecord(Client);

	char UpdateChoice = GetUpdateChoice("Are you sure you want to update this client (y/n)! ");
	if (tolower(UpdateChoice) == 'y')
	{
		vector<stClientData> vClients = LoadClientsDataFromFile(ClientsFile);
		for (stClientData& Client : vClients)
		{
			if (Client.AccountNumber == AccountNumber)
			{
				Client = ChangeClientRecord(AccountNumber);
				break;
			}
		}

		VectorToFile(vClients, ClientsFile);
		cout << "Client updated succefully ! ";
		return true;
	}
	return false;
}

void UpdateAClient()
{
	system("cls");
	PrintAHeader("Update a Client Screen");
	FindAndUpdateUser(ReadClientAccountNumber());
}

//##########################################################
//SECTION : Finding A Client
//##########################################################
void FindAClient()
{
	PrintAHeader("Find A Client Screen");
	string myAccountNumber;
	myAccountNumber = ReadClientAccountNumber();
	stClientData myClient;
	if (FindAUser(myAccountNumber, ClientsFile, myClient))
	{
		cout << "Client is found !\n";
		PrintClientRecord(myClient);
	}
	else
		cout << "Client with account number (" << myAccountNumber << ") Not Found !" << endl;
}

//##########################################################
//Transactions Menu Features
//##########################################################

//----------------------------------------------------------
//SECTION : Deposit
//----------------------------------------------------------
void DoTheDeposit(stClientData& Client, vector<stClientData>& vClients)
{
	vClients = LoadClientsDataFromFile(ClientsFile);
	for (stClientData& C : vClients)
	{
		if (C.AccountNumber == Client.AccountNumber)
		{
			C.AccountBalance = Client.AccountBalance;
			break;
		}
	}
}

void DepositMoney()
{
	stClientData Client;

	system("cls");
	PrintAHeader("Deposit Screen");

	Client = GetClient();
	PrintClientRecord(Client);
	
	
	double DepositAmmount = 0;
	do
	{
		DepositAmmount = ReadAndPrint::ReadNumber("Please enter a valid deposit ammount ");

	} while (DepositAmmount <= 0);


	if (!GetConfirmation("Are you sure you wanna perform this transaction(y/n)"))
	{
		cout << "\nTransaction Canelled.";
		return;
	}
	
	AdjustAccountBalance(Client, DepositAmmount);
	
	if (UpdateClientInFile(Client))
	{
		cout << "\nTransaction done succefully !";
		cout << "\nNew Balance: " << Client.AccountBalance;
	}
	else
		cout << "ERROR: Failed to save changes !";
		
}

//----------------------------------------------------------
//SECTION : Withdraw
//----------------------------------------------------------
bool CheckWithdrawAmomunt(double WithdrawAmmount, stClientData Client)
{
	return WithdrawAmmount >= Client.AccountBalance;
}

void WithdrawMoney()
{
	stClientData Client;

	system("cls");
	PrintAHeader("Withdraw Screen");

	Client = GetClient();
	PrintClientRecord(Client);

	double WithdrawAmmount = 0;
	do
	{
		WithdrawAmmount = ReadAndPrint::ReadNumber("Please enter a valid withdraw ammount ");

	} while (WithdrawAmmount <= 0);

	while (WithdrawAmmount > Client.AccountBalance)
	{
		cout << "The Withdraw Ammount is exceeding the account's balance you can withdraw up to: " << Client.AccountBalance;
		WithdrawAmmount = ReadAndPrint::ReadNumber("please ener a valid withdraw ammound: ");
	}

	if (!GetConfirmation("Are you sure you wanna perform this transaction(y/n)"))
	{
		cout << "\nTransaction Canelled.";
		return;
	}

	AdjustAccountBalance(Client, -1 * WithdrawAmmount);


	if (UpdateClientInFile(Client))
	{
		cout << "\nTransaction done succefully !";
		cout << "\nNew Balance: " << Client.AccountBalance;
	}
	else
		cout << "ERROR: Failed to save changes !";
}

//----------------------------------------------------------
//SECTION : Print total balances
//----------------------------------------------------------
void PrintTheBlanancesHeader()
{
	char lineChar = (char)196;
	cout << setw(100) << setfill(lineChar) << "" << endl << endl;
	cout << setfill(' ') << left << setw(23) << "| Account Number " << setw(47) << "| Client Name " << " | Balance" << endl;
	cout << endl << setw(100) << setfill(lineChar) << "" << endl;
}

void PrintTheBalancesFooter()
{
	char lineChar = (char)196;
	cout << endl << setw(100) << setfill(lineChar) << "" << endl;
}

void  PrintBalancesInAList(stClientData Client)
{
	cout << setfill(' ');
	cout << left << "| " << setw(21) << Client.AccountNumber;
	cout << "| " << setw(46) << Client.Name;
	cout << "| " << Client.AccountBalance << endl;
}

double GetTotalBalances(vector<stClientData> vClientsData)
{
	double sum = 0;
	for (stClientData& Client : vClientsData)
	{
		sum += Client.AccountBalance;
	}
	return sum;
}

void PrintTotalBalances()
{
	string FileName = ClientsFile;
	system("cls");
	vector<stClientData> vClientsData;
	vClientsData = RecordsFromLines(FileName);
	cout << setw(35) << setfill(' ') << ' ' << "Balances List (" << vClientsData.size() << ") Client(s)." << endl;
	PrintTheBlanancesHeader();

	for (stClientData Record : vClientsData)
	{
		PrintBalancesInAList(Record);
	}

	PrintTheBalancesFooter();
	cout << setw(37) << setfill(' ') << ' ' << "Total Balances = " << GetTotalBalances(vClientsData) << endl;
}

//----------------------------------------------------------
//SECTION : Transactions Menu Screen
//----------------------------------------------------------
void TransactionsMenuPrint()
{
	PrintMenuHeader("Transactions Menu Screen");
	cout << setfill(' ');
	cout << setw(12) << ' ' << "[1] Deposit" << endl;
	cout << setw(12) << ' ' << "[2] Wihdraw" << endl;
	cout << setw(12) << ' ' << "[3] Total Balances" << endl;
	cout << setw(12) << ' ' << "[4] Main Menu" << endl;
	cout << setfill('=') << setw(50) << ' ' << endl;
}

void GoBackToTransactionsMenu()
{
	cout << "\n\nPress any key to go back to the transactions menu......";
	system("pause>nul");
}

void TransactionsMenuUserChoices(enTransactionsUserChoices UserChoice)
{
	switch (UserChoice)
	{
	case enTransactionsUserChoices::Deposit:
		DepositMoney();
		GoBackToTransactionsMenu();
		break;

	case enTransactionsUserChoices::Withdraw:
		WithdrawMoney();
		GoBackToTransactionsMenu();
		break;

	case enTransactionsUserChoices::TotalBalances:
		PrintTotalBalances();
		GoBackToTransactionsMenu();
		break;

	case enTransactionsUserChoices::MainMenu:
		break;
	}
}

void ShowTransactionsMainMenu()
{
	short UserChoice;

	do {
		system("cls");
		TransactionsMenuPrint();
		UserChoice = ReadNumberInRange(1, 4, "Choose what do you want to do [1 to 4]? ");
		TransactionsMenuUserChoices((enTransactionsUserChoices)UserChoice);
	} while (UserChoice != (short)enTransactionsUserChoices::MainMenu);
}

//##########################################################
//SECTION : Printing the main menu
//##########################################################
void MainMenuPrint()
{
	PrintMenuHeader("Main Menu Screen");
	cout << setfill(' ');
	cout << setw(12) << ' ' << "[1] Show Client List" << endl;
	cout << setw(12) << ' ' << "[2] Add New Client" << endl;
	cout << setw(12) << ' ' << "[3] Delete Client" << endl;
	cout << setw(12) << ' ' << "[4] Update Client Info" << endl;
	cout << setw(12) << ' ' << "[5] Find Client" << endl;
	cout << setw(12) << ' ' << "[6] Transactions" << endl;
	cout << setw(12) << ' ' << "[7] Exit" << endl;
	cout << setfill('=') << setw(50) << ' ' << endl;
}

void MainenUserChoices(enUserChoices UserChoice)
{
	switch (UserChoice)
	{
	case enUserChoices::ShowList:
		PrintClientsData(ClientsFile);
		GoBackToMainMenu();
		break;

	case enUserChoices::AddClient:
		AddClients();
		GoBackToMainMenu();
		break;

	case enUserChoices::DeleteClient:
		DeleteAClient();
		GoBackToMainMenu();
		break;

	case enUserChoices::UpdateClient:
		UpdateAClient();
		GoBackToMainMenu();
		break;
	case enUserChoices::FindClient:
		FindAClient();
		GoBackToMainMenu();
		break;
	case enUserChoices::Transactions:
		ShowTransactionsMainMenu();
		break;
	case enUserChoices::Exit:
		cout << "Goodbye" << endl;
		break;
	}
}

void ShowMainMenu()
{
	short UserChoice;

	do {
		system("cls");
		MainMenuPrint();
		UserChoice = ReadNumberInRange(1, 7, "Choose what do you want to do [1 to 7]? ");
		MainenUserChoices((enUserChoices)UserChoice);
	} while (UserChoice != (short)enUserChoices::Exit);
}

int main()
{
	/*PrintClientsData(ClientsFile);*/
	ShowMainMenu();
	
}