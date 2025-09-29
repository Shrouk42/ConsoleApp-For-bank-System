#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

struct stClient 
{
	string  AccountNumber ;
	string  PinCode;
	string  Name ;
	string  Phone;
	double  AccountBalance;
	bool MarkForDelete = false ;

};

const string ClientsFileName = "Clients.txt";
string  ReadAccountNumber()
{
	string jk;
	cout << "Enter the Account Number : ";
	cin >> jk;
	return jk; 
}

stClient  ReadClientRecord(stClient & Client)
{
	cout << "Enter your Account Number : ";
	getline(cin >> ws, Client.AccountNumber);
	cout << "Enter your PinCode : ";
	getline(cin >> ws, Client.PinCode);
	cout << "Enter your Name : ";
	getline(cin >> ws, Client.Name);
	cout << "Enter your Phone Number : ";
	getline(cin >> ws, Client.Phone);
	cout << "Enter your Account Balance : ";
	cin >>  Client.AccountBalance;

	return Client;
}
void ShowHeader(int size)
{
	cout << "\t\t\t\t\t\tClients List " << size << " client(s)";
	cout << "\n________________________________________________________________________________________________________________\n\n";

	cout << left << setw(22)<< "| Account Number"
		<< left << setw(17) << "| Pin Code"
		<< left << setw(42) << "| Client Name"
		<< left << setw(14) << "| Phone"
		<< left << setw(12) << "| Balance"
		<< "\n________________________________________________________________________________________________________________\n";
}

void PrintClientRecord(stClient& Client)
{
	cout<< "| " << left << setw(20) << Client.AccountNumber
		<< "| " << left << setw(15) << Client.PinCode
		<< "| " << left << setw(40) << Client.Name
		<< "| " << left << setw(12) << Client.Phone
		<< "| " << left << setw(12) << Client.AccountBalance << "\n";
}
void PrintAllClientsData(vector <stClient> vClients)
{
	ShowHeader(vClients.size());
	for (stClient& client : vClients)
	{
		PrintClientRecord(client);
		cout << endl;
	}
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;


}
stClient ReadNewClient()
{
	stClient Client;

	cout << "Enter Account Number : ";
	// Extract All white space character 
	getline(cin >> ws, Client.AccountNumber);

	cout << "Enter The Pin code : ";
	getline(cin, Client.PinCode);
    cout << "Enter Name : ";
	getline(cin, Client.Name);
    cout << "Enter Phone : ";
	getline(cin, Client.Phone);
    cout << "Enter Account Balance : ";
	cin >> Client.AccountBalance;
	return Client;

}
void PrintClientCard(stClient & Client)
{
	cout << "The Client data : \n";
	cout << "AccountNumber  : " << Client.AccountNumber << "\n";
	cout << "PinCode        : " << Client.PinCode << "\n";
	cout << "Name           : " << Client.Name << "\n";
	cout << "Phone          : " << Client.Phone << "\n";
	cout << "AccountBalance : " << Client.AccountBalance << "\n";
}
vector <string> splitString(string Line , string Seperator = "#//#")
{
	vector <string> vData;
	string sword;
	size_t indx;
	while ((indx = Line.find(Seperator)) != string::npos)
	{
		sword = Line.substr(0, indx);
		if (sword != "")
			vData.push_back(sword);

		Line.erase(0, indx + Seperator.length());
    }
	if(Line !="")
		vData.push_back(Line);

	return vData;
}
string ConvertRecordToLine(stClient& Client , string Seperator = "#//#")
{
	string Line = "";
	Line += Client.AccountNumber + Seperator;
	Line += Client.PinCode + Seperator;
	Line += Client.Name + Seperator;
	Line += Client.Phone + Seperator;
	Line += to_string(Client.AccountBalance) ;
	return Line;
}
stClient ConvertLineToRecord (string Line )
{
	vector <string> MyVector = splitString(Line);
	stClient Client;
	if (MyVector.size() < 5)
		return Client;
	Client.AccountNumber = MyVector[0];
	Client.PinCode = MyVector[1];
	Client.Name = MyVector[2];
	Client.Phone = MyVector[3];
	Client.AccountBalance  = stod(MyVector[4]);

	return Client;
}
void MarkClientForDelete(string AccountNumber, vector <stClient >&  Clients)
{
	fstream MyFile(ClientsFileName, ios::in); // read Mode 
	if (MyFile.is_open()) {
		for (stClient& C : Clients)
			if (C.AccountNumber == AccountNumber)
				C.MarkForDelete = true;
		MyFile.close();
	}
}
void AddDataLineToFile(string ClientsFileName , string Line )
{
	fstream MyFile;
	MyFile.open(ClientsFileName, ios::out | ios :: app);
	if (MyFile.is_open())
	{
		MyFile << Line << endl  ;

		MyFile.close();
	}
}
void AddNewClient(vector <stClient>& vClients)
{
	stClient MyClient = ReadNewClient();
	vClients.push_back(MyClient);
	AddDataLineToFile(ClientsFileName, ConvertRecordToLine(MyClient));
}
void AddClients(vector <stClient> & vClients)
{
	char answer = 'n';
	do
	{
		
		cout << "Adding clients : \n";
		AddNewClient(vClients);
		cout << "\nClient added successfully , do u want to add more clients Y/N ?\n";
		cin >> answer;
	} while (toupper(answer) == 'Y');
}
vector <stClient>  LoadDataFromFile(string FileName )
{
	vector <stClient> vClients;		
	string Line;
	fstream MyFile;
	MyFile.open(ClientsFileName, ios:: in );
	if (MyFile.is_open())
	{
		while (getline(MyFile, Line))
		{
			stClient Client = ConvertLineToRecord(Line);
                if (Client.AccountNumber != "") 
				vClients.push_back(Client);
		}
		MyFile.close();
	}
	return vClients; 
}
vector <stClient>  SaveCleintsDataToFile(string ClientsFileName, vector <stClient> & vClients)
{
	fstream	 MyFile(ClientsFileName, ios::out);
	if (MyFile.is_open())
	{
		for (stClient& c : vClients)
		{
			if (c.MarkForDelete == false)
			{
				string Line = ConvertRecordToLine(c);
				MyFile << Line << endl;
			}
		}
		MyFile.close();
	}
	return vClients;
}

int FindIndxOfClientByAccountNum(vector <stClient> & vClients, string AccountNum)
{
	int indx = -1 ;
	for (stClient& Client : vClients)
	{
		indx++;
       if (Client.AccountNumber == AccountNum)
		{
		   return indx;
		}
	}
	return -1;
}
bool IsAccountNumberExisted(vector <stClient> vClients, string AccountNum)
{
	return  (FindIndxOfClientByAccountNum(vClients, AccountNum) != -1) ? true : false;
}
stClient  ChangeClientRecord(string AccountNum )
{
	// Extract All white space character 
	stClient Client;
	Client.AccountNumber = AccountNum;
	cout << "Enter The Pin code : ";
	getline(cin >> ws , Client.PinCode);
	cout << "Enter Name : ";
	getline(cin, Client.Name);
	cout << "Enter Phone : ";
	getline(cin, Client.Phone);
	cout << "Enter Account Balance : ";
	cin >> Client.AccountBalance;
	return  Client;
}
 bool FindClientByAccountNumber(string AccountNum , stClient & Client)
{
	 vector <stClient> vClients = LoadDataFromFile(ClientsFileName);
  
	 for (stClient & c : vClients)
	 {
		 if (c.AccountNumber == AccountNum)
		 {
			 Client = c;
			 return true;
		 }
	 }
	 return false; 
}
 bool DeleteClientByAccountNumber(vector <stClient>& vClients , string AccNum)
{
	char Answer = 'n';
	stClient Client;
	if (FindClientByAccountNumber(AccNum ,  Client))
	{
		PrintClientCard(Client);
		cout << "Are u sure u want to delete this client ?\n";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			MarkClientForDelete(AccNum, vClients);
			SaveCleintsDataToFile(ClientsFileName, vClients);
			vClients = LoadDataFromFile(ClientsFileName);
			return true;
		}
		return false;
	}
	else
		return false;
}
 bool UpdateClientByAccountNumber(string AccountNum ,vector <stClient> & vClients )
 {
	 char answer = 'n';
	 stClient Client;
	 if (FindClientByAccountNumber(AccountNum, Client))
	 {
		
		 cout << "\nAre u sure u want to update this Client? ";
		 cin >> answer;
		 if (toupper(answer) == 'Y')
		 {
			 for (stClient& c : vClients)
			 {
				 if (c.AccountNumber == AccountNum)
				 {
					c =  ChangeClientRecord(AccountNum);
					 break;
				 }
			 }
			 SaveCleintsDataToFile(ClientsFileName, vClients);
             cout << "Client Updated successfully\n";
			 return true;
		 }
		 else {
			 cout << "Client With Account number " << AccountNum << " not updated .\n";
			 return false;
		      }
	 }
	 else {
		 cout << "Client With Account number " << AccountNum << " Number not found .\n";
		 return false;
	 }
	 
 }
 void ShowMainMenuScreen()
 {
	 system("cls");
	 cout << "\n=========================================\n";
	 cout << "\t\tMain Menu screen\n";
	 cout << "=========================================\n";
	 cout << "\t[1] Show Clinets List.\n";
	 cout << "\t[2] Add New Client.\n";
	 cout << "\t[3] Delete Client.\n";
	 cout << "\t[4] Update Client Info.\n";
	 cout << "\t[5] Find Client.\n";
	 cout << "\t[6] Exit.\n";
	 cout << "=========================================\n";

 } 
 int  ShowEndScreen()
 {
	 cout << "\n-----------------------------------\n";
	 cout << "\tProgram Ends :-)";
	 cout << "\n-----------------------------------\n";
	 return 0;
 }

 bool BankSystem()
 {

	 vector  <stClient> vClients = LoadDataFromFile(ClientsFileName);

	 do {
		 int Num;
		 ShowMainMenuScreen();
		 cout << "Choose What do you Want to do [1 to 6]?  ";
		 cin >> Num;
		 string AccNum = "";
		 system("cls");

		 switch (Num)
		 {
		 case 1:
			 PrintAllClientsData(vClients);
			 break;

		 case 2:
			 system("cls");
			 cout << "__________________________________\n\n";
			 cout << "\tAdd new Client screen\n";
			 cout << "__________________________________\n";

			 AddClients(vClients);
			 break;

		 case 3:
			 system("cls");
			 cout << "__________________________________\n\n";
			 cout << "\tDelete Client screen\n";
			 cout << "__________________________________\n";

			 cout << "Enter Account Number to delete: ";
			 cin >> AccNum;
			 DeleteClientByAccountNumber(vClients, AccNum);
			 break;

		 case 4:
			 system("cls");
			 cout << "__________________________________\n\n";
			 cout << "\tUpdate Client screen\n";
			 cout << "__________________________________\n";

			 cout << "Enter Account Number to update: ";
			 cin >> AccNum;
			 UpdateClientByAccountNumber(AccNum, vClients);
			 break;

		 case 5:
		 {
			 system("cls");
			 cout << "__________________________________\n\n";
			 cout << "\tFind Client screen\n";
			 cout << "__________________________________\n";

			 cout << "Enter Account Number to find: ";

			 cin >> AccNum;
			 stClient client;
			 if (FindClientByAccountNumber(AccNum, client))
				 PrintClientCard(client);
			 else
				 cout << "Client Not Found.\n";
			 break;
		 }
		 case 6:
			 ShowEndScreen();
			 return false;

		 default:
			 cout << "Invalid choice! Please choose between 1 and 6.\n";
		 }
		 cout << "Press any key to go back to main menue ...";
		 system("pause>0");

	 } while (true);
 }

 int main()
{
	 BankSystem();
   
	 return 0  ;

}

