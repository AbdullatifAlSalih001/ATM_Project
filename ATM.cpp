#include<iostream>
#include<stdlib.h>
#include<vector>
#include<fstream>
#include<string>

using namespace std;


enum enMainMenuOption {
	eQuickWithdraw = 1,
	eNormalWithdraw = 2,
	eDeposit = 3,
	eCheckBalance = 4,
	eLogout = 5
};
enum eQuickWithdrawOptions {
	e20 = 1, e50 = 2,
	e100 = 3, e200 = 4,
	e400 = 5, e600 = 6,
	e800 = 7, e1000 = 8,
	eExit = 9
};

struct stClient {
	string AccountNumber = "";
	string PinCode = "";
	string Name = "";
	string Phone = "";
	double AccountBalance = 0;
};

string ClientsFileName = "Clients.txt";
stClient CurrentClient;

void PrintHaederScreenWithTitle(string Title) {
	cout << "---------------------------------------------------";
	cout << "\n\t\t " << Title;
	cout << "\n---------------------------------------------------\n";
}

vector<string> MySplit(string S, string Delim = "#//#") {
	short pos;
	vector <string> vString;
	string Word;

	while ((pos = S.find(Delim)) != string::npos) {
		Word = S.substr(0, pos);
		if (Word != "") {
			vString.push_back(Word);
		}
		S.erase(0, pos + Delim.length());
	}
	if (S != "")
		vString.push_back(S);

	return vString;
}

stClient ConvertOneLineToClient(string Line) {
	stClient Client;
	vector<string> vClient = MySplit(Line);

	Client.AccountNumber = vClient[0];
	Client.PinCode = vClient[1];
	Client.Name = vClient[2];
	Client.Phone = vClient[3];
	Client.AccountBalance = stod(vClient[4]);

	return Client;

}

void Login();
void ShowATMMainMenuScreen();
void QuickWithdraw();

vector<stClient> LoadAllClientsFromFile() {
	vector<stClient> vClients;

	string Line;

	fstream File;
	File.open(ClientsFileName, ios::in);
	if (File.is_open()) {
		while (getline(File, Line)) {
			vClients.push_back(ConvertOneLineToClient(Line));
		}
		File.close();
	}

	return vClients;
}

bool IsClientIsExistsInFileWithAccounNumberAndPinCode(string AccountNumber, string PinCode, stClient& CurrentClient) {

	vector<stClient> vClients = LoadAllClientsFromFile();

	for (stClient& C : vClients) {
		if (C.AccountNumber == AccountNumber && C.PinCode == PinCode) {
			CurrentClient = C;
			return true;
		}
	}

	return false;
}

string ReadAccountNumber() {
	string AccountNumber = "";
	
	cout << "Enter Account Number? ";
	getline(cin >> ws, AccountNumber);

	return AccountNumber;
}

string ReadPinCode() {
	string PinCode = "";

	cout << "Enter PinCode? ";
	getline(cin >> ws, PinCode);

	return PinCode;
}

short ReadMainMenuOption() {
	short Option = 0;
	
	cout << "Choose what do you want to do? [1] to [5]? ";
	cin >> Option;

	return Option;
}


void GoBackToMainMenu() {

	cout << "\n\nPress any key to go back to Main Menue ... :-) ";
	system("pause > 0");
	
	ShowATMMainMenuScreen();
}

void CheckBalance() {
	PrintHaederScreenWithTitle("Check Balance Screen");
	cout << "\nYour Balance Is : "
		<< CurrentClient.AccountBalance
		<< endl;

	GoBackToMainMenu();
}

double ReadAmount() {
	double Amount = 0;

	do {
		cout << "\nEnter a positive Deposit Amount? ";
		cin >> Amount;
	} while (Amount < 0);
	return Amount;
}

string ConvertOneClientrecordToOneLine(stClient Client , string Delem = "#//#") {
	string Line = Client.AccountNumber + Delem ;
	Line += Client.PinCode + Delem;
	Line += Client.Name + Delem;
	Line += Client.Phone + Delem;
	Line += to_string(Client.AccountBalance);

	return Line;
}

void UpdateClientsInFile(vector<stClient> vClients) {
	fstream File;
	File.open(ClientsFileName, ios::out);
	if (File.is_open()) {
		string Line = "";
		for (stClient& C : vClients) {
			Line = ConvertOneClientrecordToOneLine(C);
			File << Line << endl;
		}
		File.close();
	}
}

void UpdateAcountBalanceInClientFile(double Amount) {
	vector<stClient> vClients;
	vClients = LoadAllClientsFromFile();

	for (stClient& C : vClients) {
		if (C.AccountNumber == CurrentClient.AccountNumber) {
			C.AccountBalance += Amount;
			CurrentClient = C;
		}
	}
	UpdateClientsInFile(vClients);
	cout << "\nDone Successfully , New Balance is : "
		<< CurrentClient.AccountBalance << endl;
}

void Deposit() {

	PrintHaederScreenWithTitle("Deposit Screen");
	double Amount = ReadAmount();
	char Answer = 'y';

	cout << "\nAre you sure you want perform this transaction? y/n ? ";
	cin >> Answer;

	if (tolower(Answer) == 'y') {
		UpdateAcountBalanceInClientFile(Amount);
	}

	GoBackToMainMenu();
	
}

void ShowQuickWithdrawScreen() {
	cout << "===================================================\n";
	cout << "\t\t Quick Withdraw\n";
	cout << "===================================================\n";
	cout << "\t [1] 20  \t [2] 50\n";
	cout << "\t [3] 100 \t [4] 200\n";
	cout << "\t [5] 400 \t [6] 600\n";
	cout << "\t [7] 800 \t [8] 1000\n";
	cout << "\t [9] Exit \n";
	cout << "===================================================\n";
	cout << "Your Balance is : " << CurrentClient.AccountBalance
		<<endl;
}
double GetAmountFromQuickWithdrawOption(eQuickWithdrawOptions Option) {
	double Amounts[] = { 20.0,50.0,100.0,200.0,400.0,600.0,800.0,1000.0};
	return Amounts[(short)Option - 1];
}

bool IsValidAmount(double Amount) {
	return (Amount <= CurrentClient.AccountBalance);
}

short ReadQuickWithdrawOption() {
	short Option = 0;
	cout << "\nChoose what to withdraw from [1] to [8]  ";
	cin >> Option;
	return Option;
}

void QuickWithdraw() {
	system("cls");
	ShowQuickWithdrawScreen();
	eQuickWithdrawOptions Option = (eQuickWithdrawOptions)ReadQuickWithdrawOption();
	double Amount = GetAmountFromQuickWithdrawOption(Option);

	while (!IsValidAmount(Amount) && Option != eQuickWithdrawOptions::eExit) {
		cout << "\nThe amount exceeds your balance , make another choice ";
		cout << "\nPress any key to continue...";
		system("pause > 0");

		system("cls");
		ShowQuickWithdrawScreen();
		Option = (eQuickWithdrawOptions)ReadQuickWithdrawOption();
		Amount = GetAmountFromQuickWithdrawOption(Option);
	}
	if (Option != eQuickWithdrawOptions::eExit) {
		char Answer = 'Y';
		cout << "\nAre you sure you want to perform this transaction ? y/n ? ";
		cin >> Answer;

		if (tolower(Answer) == 'y') {
			UpdateAcountBalanceInClientFile(-1 * GetAmountFromQuickWithdrawOption(Option));
		}
	}
	GoBackToMainMenu();
}

bool IsMultipleOfNumber(int Number, int Amount) {
	return (Amount % Number) == 0;
}

double ReadAmountMultipleOf5S() {
	double Amount = 0;

	do {
		cout << "\nEnter an amount multiple of 5's ? ";
		cin >> Amount;
	} while (!IsMultipleOfNumber(5, (int)Amount));

	return Amount;
}

void NormalWithdraw() {
	system("cls");
	PrintHaederScreenWithTitle("Normal Withdraw");
	double Amount = 0;
	do {
		if (Amount > CurrentClient.AccountBalance) {
			cout << "\nThe amount exceeds your balance , make another choice ";
			cout << "\nPress any key to continue...";
			system("pause > 0");
			system("cls");
			PrintHaederScreenWithTitle("Normal Withdraw");
		}
		Amount = ReadAmountMultipleOf5S();
	
	} while (Amount > CurrentClient.AccountBalance);

	char Answer = 'y';
	cout << "\nAre you Sure you want to perform this transaction ? y / n ? ";
	cin >> Answer;

	if (tolower(Answer) == 'y') {
		UpdateAcountBalanceInClientFile(-1 * Amount);
	}
	GoBackToMainMenu();
}

void PerformanceMainMenuOption(enMainMenuOption Option) {
	switch (Option) {
	case enMainMenuOption::eQuickWithdraw:
		QuickWithdraw();
		break;
	case enMainMenuOption::eNormalWithdraw:
		NormalWithdraw();
		break;
	case enMainMenuOption::eDeposit:
		system("cls");
		Deposit();
		break;
	case enMainMenuOption::eCheckBalance:
		system("cls");
		CheckBalance();
		break;
	case enMainMenuOption::eLogout:
		system("cls");
		Login();
		break;
	}
}

void ShowATMMainMenuScreen() {
	system("cls");
	cout << "===================================================\n";
	cout << "\t\t ATM Main Menu Screen\n";
	cout << "===================================================\n";
	cout << "\t [1] Quick Withdraw.\n";
	cout << "\t [2] Normal Withdraw.\n";
	cout << "\t [3] Deposit.\n";
	cout << "\t [4] Check Balance.\n";
	cout << "\t [5] Logout.\n";
	cout << "===================================================\n";

	PerformanceMainMenuOption((enMainMenuOption)ReadMainMenuOption());

}

void Login() {
	string AccountNumber = "", PinCode = "";
	bool LoginFaild = false;
	do {

		system("cls");
		PrintHaederScreenWithTitle("Login Screen");

		if (LoginFaild) {
			cout << "Invalid AccountNumber/PinCode!\n";
		}

		AccountNumber = ReadAccountNumber();
		PinCode = ReadPinCode();

		LoginFaild = !IsClientIsExistsInFileWithAccounNumberAndPinCode(AccountNumber, PinCode, CurrentClient);

	} while (LoginFaild);

	ShowATMMainMenuScreen();

}

int main() {
	
	Login();

	system("pause>0");
	return 0;
}