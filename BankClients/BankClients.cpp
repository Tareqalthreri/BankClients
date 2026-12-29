#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include<iomanip>

using namespace std;


enum enMainMenueOptions
{
	eShowAllClients = 1, eAddNewClient = 2, eDeleteClient = 3,
	eUpdateClient = 4, eFindClient = 5, eTransaction = 6, eExit = 7
};

enum enTransactionsMenueOptions
{
	eDeposit = 1, eWithDraw = 2, eTotalBalance = 3, MainMenue = 4
};
struct stClient
{
	string AccountNumber = "";
	string PinCode = "";
	string FullName = "";
	string Phone = "";
	double AccountBalance = 0;
	bool MarkForDelete = false;
};
const string ClientsFileName = "Clients.txt";
void PrintClientCard(const stClient& Client);
void ShowMainMenue();
void ShowTransactionMenue();



vector<string> SplitString(string S1, string Delimiter)
{
	vector<string> vString;

	string Token = "";
	short pos = 0;

	while ((pos = S1.find(Delimiter)) != std::string::npos) {

		Token = S1.substr(0, pos);

		if (Token != "")
		{
			vString.push_back(Token);
		}
		S1.erase(0, pos + Delimiter.length());
	}
	if (S1 != "")
	{
		vString.push_back(S1);
	}
	return vString;
}
string ConvertRecordToDataLine(const stClient& Client, string Delimiter = "#//#")
{
	string sClientRecord = "";

	sClientRecord += Client.AccountNumber + Delimiter;
	sClientRecord += Client.PinCode + Delimiter;
	sClientRecord += Client.FullName + Delimiter;
	sClientRecord += Client.Phone + Delimiter;
	sClientRecord += to_string(Client.AccountBalance);

	return sClientRecord;
}
stClient ConvertDataLineToRecord(string DataLine, string Delimiter = "#//#")
{
	vector<string> vClientRecord = SplitString(DataLine, Delimiter);

	stClient Client;

	Client.AccountNumber = vClientRecord.at(0);
	Client.PinCode = vClientRecord.at(1);
	Client.FullName = vClientRecord.at(2);
	Client.Phone = vClientRecord.at(3);
	Client.AccountBalance = stod(vClientRecord.at(4));

	return Client;
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{
	vector<stClient> vClients;

	fstream MyFile;

	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{

		string DataLine = "";
		stClient Client;

		while (getline(MyFile, DataLine))
		{
			Client = ConvertDataLineToRecord(DataLine);

			if (Client.AccountNumber == AccountNumber)
			{
				MyFile.close();
				return true;
			}
			vClients.push_back(Client);
		}

		MyFile.close();
	}
	return false;
}

vector<stClient> LoadClientsDataFromFile(string FileName)
{
	vector<stClient> vClients;
	fstream MyFile;

	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string DataLine;
		stClient Client;

		while (getline(MyFile, DataLine))
		{
			Client = ConvertDataLineToRecord(DataLine);

			vClients.push_back(Client);
		}

		MyFile.close();
	}
	return vClients;
}
vector<stClient> SaveClientsDataToFile(string FileName, const vector<stClient>& vClients)
{
	fstream MyFile;

	MyFile.open(FileName, ios::out);

	if (MyFile.is_open())
	{
		string DataLine = "";

		for (const stClient& Client : vClients)
		{
			if (Client.MarkForDelete == false)
			{
				DataLine = ConvertRecordToDataLine(Client);

				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}
	return vClients;
}
void AddDataLineToFile(string DataLine, string FileName)
{
	fstream MyFile;

	MyFile.open(FileName, ios::out | ios::app);

	if (MyFile.is_open())
	{
		MyFile << DataLine << endl;

		MyFile.close();
	}
}



stClient ReadNewClient()
{
	stClient Client;

	cout << "\nEnter Account Number: ";
	getline(cin >> ws, Client.AccountNumber);


	while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName))
	{
		cout << "\nClient With (" << Client.AccountNumber
			<< ") already exists, Enter Another Account Number: ";

		getline(cin >> ws, Client.AccountNumber);
	}
	cout << "\nEnter PinCode       : ";
	getline(cin, Client.PinCode);

	cout << "\nEnter FullName      : ";
	getline(cin, Client.FullName);

	cout << "\nEnter Phone Number   : ";
	getline(cin, Client.Phone);

	cout << "\nEnter Account Balance  : ";
	cin >> Client.AccountBalance;

	return Client;
}
stClient UpdateClientData(string AccountNumber)
{
	stClient Client;

	Client.AccountNumber = AccountNumber;

	cout << "\n\nEnter PinCode       : ";
	getline(cin >> ws, Client.PinCode);

	cout << "\nEnter FullName      : ";
	getline(cin, Client.FullName);

	cout << "\nEnter Phone Number   : ";
	getline(cin, Client.Phone);

	cout << "\nEnter Account Balance  : ";
	cin >> Client.AccountBalance;

	return Client;
}
short ReadNumberInRange(string Message, short Min, short Max) {
	short Number;
	cout << Message;
	cin >> Number;

	while (cin.fail() || Number < Min || Number > Max)
	{
		if (cin.fail())
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}

		cout << "Invalid Number, Enter a number between "
			<< Min << " and " << Max << ": ";

		cin >> Number;
	}

	return Number;
}
string ReadClientAccountNumber()
{
	string AccountNumber = "";
	cout << "\nPlease Enter Account Number? ";
	getline(cin >> ws, AccountNumber);

	return AccountNumber;
}
enMainMenueOptions ReadMainMenueOption()
{
	return (enMainMenueOptions)ReadNumberInRange("Choose What Do You Want To Do? [1 to 7]? ", 1, 7);
}
enTransactionsMenueOptions ReadTransactionMenueOption()
{
	return (enTransactionsMenueOptions)ReadNumberInRange("Choose What Do You Want To Do? [1 to 4]? ", 1, 4);
}



void AddNewClient()
{
	stClient Client = ReadNewClient();

	AddDataLineToFile(ConvertRecordToDataLine(Client), ClientsFileName);

}
void AddNewClients()
{
	char AddMore = 'Y';

	do
	{
		//system("cls");
		cout << "Add New Client:\n";

		AddNewClient();

		cout << "\n\nClient Added Successfully, Do You Want To Add More Clients? [Y | N] ";
		cin >> AddMore;

		
	} while (toupper(AddMore) == 'Y');
}


bool FindClientByAccountNumber(string AccountNumber, const vector<stClient>& vClients, stClient& Client)
{

	for (const stClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}

	return false;
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector<stClient>& vClients)
{

	for (stClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			C.MarkForDelete = true;
			return true;
		}
	}
	return false;
}

bool DeleteClientByAccountNumber(string AccountNumber, vector<stClient>& vClients)
{
	stClient Client;
	char ConfirmDeletion = 'n';

	if (FindClientByAccountNumber(AccountNumber , vClients , Client))
	{
		PrintClientCard(Client);

		cout << "\n\nAre You Sure, You Want Delete This Client? [Y | N]? ";
		cin >> ConfirmDeletion;

		if (toupper(ConfirmDeletion) == 'Y')
		{
			MarkClientForDeleteByAccountNumber(AccountNumber, vClients);

			SaveClientsDataToFile(ClientsFileName, vClients);

			vClients = LoadClientsDataFromFile(ClientsFileName);

			cout << "\n\n Client Deleted Successfully.\n";
			return true;
		}
	}
	else
	{
		cout << "\n\nClient With Account Number (" << AccountNumber << ") is Not Found!\n";
		return false;
	}

}

bool UpdateClientByAccountNumber(string AccountNumber, vector<stClient>& vClients)
{

	stClient Client;
	char ComfirmUpdate = 'n';

	if (FindClientByAccountNumber(AccountNumber , vClients , Client))
	{
		PrintClientCard(Client);

		cout << "\n\nAre You Sure, You Want Update This Client? [Y | N]? ";
		cin >> ComfirmUpdate;

		if (toupper(ComfirmUpdate) == 'Y')
		{

			for (stClient& Client : vClients)
			{
				if (Client.AccountNumber == AccountNumber)
				{
					Client = UpdateClientData(Client.AccountNumber);
					break;
				}
			}

			SaveClientsDataToFile(ClientsFileName, vClients);
			return true;
		}
	}
	else
	{
		cout << "\n\nClient With Account Number (" << AccountNumber << ") is Not Found!";
		return false;
	}

}

bool DepositBalanceToClientByAccountNumbe(string AccountNumber,double Amount , vector<stClient>& vClients)
{
	char Answer = 'n';

	cout << "\n\nAre you sure you want perfrom this transaction? [Y | N]? ";
	cin >> Answer;

	if (toupper(Answer) == 'Y')
	{

		for (stClient& Client : vClients)
		{
			if (Client.AccountNumber == AccountNumber)
			{
				Client.AccountBalance += Amount;
				SaveClientsDataToFile(ClientsFileName, vClients);
				cout << "\n\nDone Successfully. New balance is: " << Client.AccountBalance;
				return true;
			}
		}
	}

	return false;
}

void PrintClientCard(const stClient& Client) {

	cout << "\nThe Following are The Client Details: \n";
	cout << "-----------------------------------\n";
	cout << "\nAccount Number : " << Client.AccountNumber;
	cout << "\nPinCode        : " << Client.PinCode;
	cout << "\nName           : " << Client.FullName;
	cout << "\nPhone          : " << Client.Phone;
	cout << "\nAccount Balance: " << Client.AccountBalance;
	cout << "\n-----------------------------------\n";
}

void PrintClientRecord(const stClient& Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.FullName;
	cout << "| " << setw(12) << left << Client.Phone;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}
void PrintAllClientsData(const vector <stClient>& vClients)
{
	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ")Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	if (vClients.size() == 0)
	{
		cout << "\t\t\tNo Clients Available In This System!";
	}
	else
	{
		for (const stClient& Client : vClients)
		{
			PrintClientRecord(Client);
			cout << endl;
		}

	}	
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n"<<right << endl;

}

void PrintClientRecordBalanceLine(const stClient& Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(40) << left << Client.FullName;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}
void PrintBalanceList(const vector <stClient>& vClients)
{
	cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ") Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	double TotalBalances = 0;

	if (vClients.size() == 0)
	{
		cout << "\t\t\tNo Clients Available In This System!";
	}
	else
	{
		for (const stClient& Client : vClients)
		{
			PrintClientRecordBalanceLine(Client);
			TotalBalances += Client.AccountBalance;
			cout << endl;
		}

	}
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << right << endl;

	cout << "\t\t\t\t\t Total Balances = " << TotalBalances;
}



void ShowAllClientsScreen()
{
	vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	PrintAllClientsData(vClients);
}
void ShowAddNewClientsScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tAdd New Clients Screen";
	cout << "\n-----------------------------------\n";

	AddNewClients();
}
void ShowDeleteClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tDelete Client Screen";
	cout << "\n-----------------------------------\n";

	vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	string AccountNumber = ReadClientAccountNumber();
	DeleteClientByAccountNumber(AccountNumber, vClients);

}
void ShowUpdateClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tUpdate Client Info Screen";
	cout << "\n-----------------------------------\n";
	vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	string AccountNumber = ReadClientAccountNumber();

	UpdateClientByAccountNumber(AccountNumber, vClients);

}
void ShowFindClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tFind Client Screen";
	cout << "\n-----------------------------------\n";

	stClient Client;
	vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();

	if (FindClientByAccountNumber(AccountNumber , vClients , Client))
	{
		PrintClientCard(Client);

	}
	else
	{
		cout << "\n\nClient With Account Number (" << AccountNumber << ") is Not Found!";
	}

}

void ShowDepositScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tDeposit Screen";
	cout << "\n-----------------------------------\n";

	vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	string AccountNumber = ReadClientAccountNumber();

	stClient Client;
	while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nClient With [" << AccountNumber << "] Does Not Exist.\n";
		AccountNumber = ReadClientAccountNumber();

	}

	PrintClientCard(Client);

	double Amount = 0;
	cout << "\nPlease Enter Deposit Amount? ";
	cin >> Amount;
	

	DepositBalanceToClientByAccountNumbe(AccountNumber, Amount, vClients);

}
void ShowWithDrawScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tWithDraw Screen";
	cout << "\n-----------------------------------\n";

	vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	string AccountNumber = ReadClientAccountNumber();

	stClient Client;
	while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nClient With [" << AccountNumber << "] Dose Not Exist.\n";
		AccountNumber = ReadClientAccountNumber();

	}

	PrintClientCard(Client);

	double Amount = 0;
	cout << "\nPlease Enter WithDraw Amount? ";
	cin >> Amount;

	while (Amount > Client.AccountBalance)
	{
		cout << "\nAmount Exceeds the Balance, You Can WithDraw up to : " << Client.AccountBalance << endl;
		cout << "Please Enter Another Amount? ";
		cin >> Amount;
	}


	DepositBalanceToClientByAccountNumbe(AccountNumber, Amount * -1, vClients);
}
void ShowTotalBalancesScreen()
{
	
	vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	PrintBalanceList(vClients);


}
void ShowEndScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tProgram Ends :-)";
	cout << "\n-----------------------------------\n";
}

void GoBackToTransactionMenue()
{
	cout << "\n\nPress any key to go back to Transactions Menue...";
	system("pause>0");
	ShowTransactionMenue();
}
void PerformTransactionMenueOption(enTransactionsMenueOptions TransactionMenue)
{

	switch (TransactionMenue)
	{
	case eDeposit:
		system("cls");
		ShowDepositScreen();
		GoBackToTransactionMenue();
		break;
	case eWithDraw:
		system("cls");
		ShowWithDrawScreen();
		GoBackToTransactionMenue();
		break;
	case eTotalBalance:
		system("cls");
		ShowTotalBalancesScreen();
		GoBackToTransactionMenue();
		break;
	case MainMenue:

		ShowMainMenue();
		break;
	}
}
void ShowTransactionMenue()
{
	system("cls");
	cout << "=============================================\n";
	cout << setw(35) << "Transaction Menue Screen\n";
	cout << "=============================================\n";
	cout << setw(27) << "[1] Deposit." << endl;
	cout << setw(28) << "[2] WithDraw." << endl;
	cout << setw(33) << "[3] Total Balance." << endl;
	cout << setw(30) << "[4] Main Menue." << endl;
	cout << "=============================================\n";
	PerformTransactionMenueOption(ReadTransactionMenueOption());
}


void GoBackToMainMenu()
{
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	ShowMainMenue();
}
void PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
{
	
	switch (MainMenueOption)
	{
	case eShowAllClients:

		system("cls");
		ShowAllClientsScreen();
		GoBackToMainMenu();
		break;
	case eAddNewClient:

		system("cls");
		ShowAddNewClientsScreen();
		GoBackToMainMenu();
		break;

	case eDeleteClient:

		system("cls");
		ShowDeleteClientScreen();
		GoBackToMainMenu();
		break;

	case eUpdateClient:
		
		system("cls");
		ShowUpdateClientScreen();
		GoBackToMainMenu();

		break;
	case eFindClient:
		system("cls");
		ShowFindClientScreen();
		GoBackToMainMenu();
		break;

	case eTransaction:
		ShowTransactionMenue();
		break;
	case eExit:
		system("cls");
		ShowEndScreen();
		break;
	}
}
void ShowMainMenue()
{
	system("cls");
	cout << "=============================================\n";
	cout << setw(30) << "Main Menue Screen\n";
	cout << "=============================================\n";
	cout << setw(30) << "[1] Show Client List." << endl;
	cout << setw(28) << "[2] Add New Client." << endl;
	cout << setw(27) << "[3] Delete Client." << endl;
	cout << setw(27) << "[4] Update Client." << endl;
	cout << setw(25) << "[5] Find Client." << endl;
	cout << setw(26) << "[6] Transactions." << endl;
	cout << setw(18) << "[7] Exit." << endl;
	cout << "=============================================\n";
	PerfromMainMenueOption(ReadMainMenueOption());
}
int main()
{
	ShowMainMenue();
	system("pause>0");
	return 0;
}