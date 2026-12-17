#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip> 
using namespace std;

const string fileName = "Clients.txt";

enum enMainMenuOption { eQuickW = 1, eNormalW, eDeposit, eBalance, eLogout };
enum enQuickWithdrawOptions { e20 = 1, e50, e100, e200, e400, e600, e800, e1000, eExit };

struct stClient {
	string AccuontNum = "";
	string PinCode = "";
	string Name = "";
	string Phone = "";
	double AccountBalance = 0;
};

stClient CurrentClient;

void MainMenuScreen();
void Login();

short ReadQuickWithDraw()
{
	short num;
	do {
		cout << "Choose What to Withdraw From[1]to[8] ?";
		cin >> num;
	} while (num < 1 || num>9);

	return num;
}


string ReadAccountNumber()
{
	string acc;
	cout << "Please Enter Account Number :";
	getline(cin >> ws, acc);
	return acc;
}


string ReadPinCode()
{
	string Pincode;
	cout << "Please Enter PinCode :";
	getline(cin, Pincode);
	return Pincode;
}


enMainMenuOption ReadChoice()
{
	short choice;
	do {
		cout << "Choose What Do You Want to Do ? [1 to 5] ?\n";
		cin >> choice;
	} while (choice < 1 || choice>5);
	return enMainMenuOption(choice);
}


vector <string> SplitString(string str, string delim)
{
	vector<string> vwords;
	string sword;
	size_t pos = 0;

	while ((pos = str.find(delim)) != string::npos)
	{
		sword = str.substr(0, pos);
		if (sword != " ")
			vwords.push_back(sword);
		str.erase(0, pos + delim.length());
	}
	if (str != " ")
		vwords.push_back(str);

	return vwords;
}



stClient convertLineToRecord(string str)
{
	stClient Client;
	vector<string> vDataClient = SplitString(str, "#//#");
	Client.AccuontNum = vDataClient[0];
	Client.PinCode = vDataClient[1];
	Client.Name = vDataClient[2];
	Client.Phone = vDataClient[3];
	Client.AccountBalance = stod(vDataClient[4]);

	return Client;
}


string ConvertRecordToLine(stClient Client, string delim = "#//#")
{
	string SdataClient = "";
	SdataClient += Client.AccuontNum + delim;
	SdataClient += Client.PinCode + delim;
	SdataClient += Client.Name + delim;
	SdataClient += Client.Phone + delim;
	SdataClient += to_string(Client.AccountBalance);
	return SdataClient;
}


vector<stClient> LoadClientsDataFromFile()
{
	vector <stClient> vClients;
	fstream myfile;
	stClient Client;

	myfile.open(fileName, ios::in);
	if (myfile.is_open())
	{
		string stline;
		while (getline(myfile, stline))
		{
			Client = convertLineToRecord(stline);
			vClients.push_back(Client);
		}
		myfile.close();
	}
	return vClients;

}



void PrintLoginScreen()
{
	cout << "------------------------------------\n";
	cout << "\t\tLogin Screen\n";
	cout << "------------------------------------\n";

}

void saveDataClientsToFile(vector <stClient>& vClients)
{
	fstream myfile;
	myfile.open(fileName, ios::out);
	if (myfile.is_open())
	{
		string line = "";
		for (stClient& C : vClients)
		{
			line = ConvertRecordToLine(C);
			myfile << line << endl;
		}
		myfile.close();
	}
}



bool FindClientbyAccountNemberAndPinCode(string AccountNum, string PinCode, stClient& Client)
{
	vector <stClient>vClients = LoadClientsDataFromFile();

	for (stClient& C : vClients)
	{
		if (C.AccuontNum == AccountNum && C.PinCode == PinCode)
		{
			Client = C;
			return true;
		}
	}

	return false;
}




void BackToMainMenu()
{
	cout << "\nPress Any Key To Go Back to Main Menu Screen...\n";
	system("Pause>nul");
	MainMenuScreen();
}


short GetQuickWithdrawAmount(enQuickWithdrawOptions Option)
{
	switch (Option)
	{
	case enQuickWithdrawOptions::e20:
		return 20;
	case enQuickWithdrawOptions::e50:
		return 50;
	case enQuickWithdrawOptions::e100:
		return 100;
	case enQuickWithdrawOptions::e200:
		return 200;
	case enQuickWithdrawOptions::e400:
		return 400;
	case enQuickWithdrawOptions::e600:
		return 600;
	case enQuickWithdrawOptions::e800:
		return 800;
	case enQuickWithdrawOptions::e1000:
		return 1000;
	default:
		return 0;
	}
}


void PerformQuickWithdrawScreen(enQuickWithdrawOptions option, double& balance)
{
	short WithdrawAmmount = GetQuickWithdrawAmount(option);

	if (WithdrawAmmount > balance)
	{
		cout << "\nthe ammount exceeds your balance. \nMake Another Choice.\n\n";
		return;
	}

	balance -= WithdrawAmmount;
	cout << "Done Successfully.New Balance is " << balance << endl;

}


void QuickWithdrawScreen()
{
	cout << "\n===========================================\n";
	cout << "\t\tQuick Withdraw Screeen\n";
	cout << "===========================================\n";

	cout << "\t[1] 20\t[2] 50\n";
	cout << "\t[3] 100\t[4] 200\n";
	cout << "\t[5] 400\t[6] 600\n";
	cout << "\t[7] 800\t[8] 1000\n";
	cout << "\t[9] Exit.\n";
	cout << "===========================================\n";

	cout << "Your Balance is " << CurrentClient.AccountBalance << endl;

	enQuickWithdrawOptions ammount = enQuickWithdrawOptions(ReadQuickWithDraw());
	if (ammount == enQuickWithdrawOptions::eExit)
	{
		MainMenuScreen();
	}
	vector <stClient> vClients = LoadClientsDataFromFile();
	char answer = 'n';
	cout << "Are you Sure You Want to Perform this Transaction?? (y/n)";
	cin >> answer;
	if (toupper(answer) == 'Y')
	{
		PerformQuickWithdrawScreen(ammount, CurrentClient.AccountBalance);

		for (stClient& C : vClients)
		{
			if (C.AccuontNum == CurrentClient.AccuontNum)
			{
				C.AccountBalance = CurrentClient.AccountBalance;
				break;
			}
		}
	}
	saveDataClientsToFile(vClients);
}


void NormalWithdrawScreen()
{
	cout << "==========================================\n";
	cout << "\t\tNormal Withdraw Screen\n";
	cout << "==========================================\n";

	vector<stClient> vClients = LoadClientsDataFromFile();
	int ammount = 0;
	char answer = 'n';
	do
	{
		cout << "\nEnter An Ammount Multiple of 5`s ?";
		cin >> ammount;
	} while (ammount % 5 != 0 || ammount <= 0);


	while (CurrentClient.AccountBalance < ammount)
	{
		cout << "\nthe ammount exceeds your balance\nmake another choice.\n\n";
		do
		{
			cout << "\nEnter An Ammount Multiple of 5`s ?";
			cin >> ammount;
		} while (ammount % 5 != 0 || ammount <= 0);
	}

	cout << "Are you sure you want to perform this transaction (y/n) ?";
	cin >> answer;
	if (toupper(answer) == 'Y')
	{
		CurrentClient.AccountBalance -= ammount;
		cout << "Done Successfully.New Balance is " << CurrentClient.AccountBalance << endl;
		for (stClient& c : vClients)
		{
			if (c.AccuontNum == CurrentClient.AccuontNum)
			{
				c.AccountBalance = CurrentClient.AccountBalance;
				break;
			}
		}
	}
	saveDataClientsToFile(vClients);
}


void DepositScreen()
{
	cout << "======================================\n";
	cout << "\t\tDeposit Screen\n";
	cout << "======================================\n";

	vector <stClient> vClients = LoadClientsDataFromFile();
	char answer = 'n';
	double ammount = 0;
	cout << "Enter a Positive Deposit Ammount :";
	cin >> ammount;
	while (ammount < 0)
	{
		cout << "Enter a Positive Deposit Ammount :";
		cin >> ammount;
	}

	cout << "\nAre you sure you want to perform this transaction (y/n) ?";
	cin >> answer;
	if (tolower(answer) == 'y')
	{
		CurrentClient.AccountBalance += ammount;
		for (stClient& c : vClients)
		{
			if (c.AccuontNum == CurrentClient.AccuontNum)
			{
				c.AccountBalance = CurrentClient.AccountBalance;
				break;
			}
		}
		cout << "Done Successfully.New Balance is " << CurrentClient.AccountBalance << endl;
	}
	saveDataClientsToFile(vClients);

}

void CheckBalanceScreen()
{
	cout << "===========================================\n";
	cout << "\t\tCheck Balance Screen\n";
	cout << "===========================================\n";
	cout << "\nYour Balance is " << CurrentClient.AccountBalance << endl;
}


void PerformMainMenuScreen(enMainMenuOption choice)
{
	switch (choice)
	{
	case enMainMenuOption::eQuickW:
		system("cls");
		QuickWithdrawScreen();
		BackToMainMenu();
		break;

	case enMainMenuOption::eNormalW:
		system("cls");
		NormalWithdrawScreen();
		BackToMainMenu();
		break;

	case enMainMenuOption::eDeposit:
		system("cls");
		DepositScreen();
		BackToMainMenu();
		break;

	case enMainMenuOption::eBalance:
		system("cls");
		CheckBalanceScreen();
		BackToMainMenu();
		break;

	case enMainMenuOption::eLogout:
		Login();
	}

}


void MainMenuScreen()
{
	system("cls");
	cout << "==============================================\n";
	cout << "\t\tAtm Main Menu Screen\n";
	cout << "==============================================\n";
	cout << "\t[1]Quick Withdraw.\n";
	cout << "\t[2]Normal Withdraw.\n";
	cout << "\t[3]Deposit.\n";
	cout << "\t[4]Check Balance.\n";
	cout << "\t[5]Logout.\n";
	cout << "==============================================\n";

	enMainMenuOption Choice = ReadChoice();

	PerformMainMenuScreen(Choice);
}



void Login()
{

	bool LoginFailed = false;
	do {

		system("cls");
		PrintLoginScreen();
		if (LoginFailed)
		{
			cout << "\nInvalid UserName/Password,Please Try Again\n";
		}

		string AccountNumber = ReadAccountNumber();
		string PinCode = ReadPinCode();

		LoginFailed = !FindClientbyAccountNemberAndPinCode(AccountNumber, PinCode, CurrentClient);

	} while (LoginFailed);

	MainMenuScreen();
}

int main()
{
	Login();

	system("pause>nul");
	return 0;
}


