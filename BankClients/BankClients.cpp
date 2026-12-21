#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include<iomanip>

using namespace std;

const string ClientsFileName = "Clients.txt";

struct stClient
{
	string AccountNumber = "";
	string PinCode = "";
	string FullName = "";
	string Phone = "";
	double AccountBalance = 0;
	bool MarkForDelete = false;
};

stClient ReadNewClient()
{
	stClient Client;

	cout << "\nEnter Account Number: ";
	getline(cin >> ws, Client.AccountNumber);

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
void AddNewClient()
{
	stClient Client = ReadNewClient();

	AddDataLineToFile(ConvertRecordToDataLine(Client), ClientsFileName);

}
void AddClients()
{
	char AddMore = 'Y';

	do
	{
		system("cls");

		cout << "Add New Client:\n";

		AddNewClient();

		cout << "\n\nClient Added Successfully, Do You Want To Add More Clients? [Y | N] ";
		cin >> AddMore;

	} while (toupper(AddMore) == 'Y');
}
