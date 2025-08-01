// bank.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <string>
#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
using namespace std;
const string FileName = "Clients.txt";

struct sClients
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool Mark = false;
};

vector<string>Split(string S1)
{
	vector<string>vString;

	string sWord;
	string space = "#//#";
	int pos;

	while ((pos = S1.find(space)) != string::npos)
	{
		sWord = (S1.substr(0, pos));

		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		S1.erase(0, pos + space.length());
	}
	if (S1 != "")
	{
		vString.push_back(S1);
	}
	return vString;
}

sClients Convert_to_Record(string S1)
{
	sClients Client;
	vector <string>S2 = Split(S1);

	Client.AccountNumber = S2[0];
	Client.PinCode = S2[1];
	Client.Name = S2[2];
	Client.Phone = S2[3];
	Client.AccountBalance = stod(S2[4]);

	return Client;
}

vector<sClients> Read_File(string FileName, ios::openmode Mode)
{
	string Line;
	vector<sClients>vClient;

	fstream MyFile;

	MyFile.open(FileName, Mode);

	if (MyFile.is_open())
	{
		while (getline(MyFile, Line))
		{
			vClient.push_back(Convert_to_Record(Line));
		}
	}
	return vClient;
}

bool search(vector<sClients>& vClients, string& AccountNumber)
{

	for (sClients& c : vClients)
	{
		if (c.AccountNumber == AccountNumber)
		{
			return true;
		}
	}
	return false;
}

string Convert_to_Line(sClients Client)
{
	string s2;

	s2 += Client.AccountNumber + "#//#";
	s2 += Client.PinCode + "#//#";
	s2 += Client.Name + "#//#";
	s2 += Client.Phone + "#//#";
	s2 += to_string(Client.AccountBalance);

	return s2;
}

void Write_File(string FileName, vector<sClients>& vClients, ios::openmode Mode) 
{//فويد لانها بتكتب بس مبترجعش حاجه 
	fstream MyFile;

	MyFile.open(FileName, Mode);

	if (MyFile.is_open())
	{
		for (sClients c1 : vClients)
		{
			if (c1.Mark == false) // شرط عشان فنكشن الديليت 
			{
				MyFile << Convert_to_Line(c1) << endl;
			}
		}
	}
	MyFile.close();
}

vector<sClients>Add(vector<sClients>& vClients)
{
	sClients Client;

	bool loop = true;
	char more = ' ';

	cout << "-----------------------------------" << endl;
	cout << " Add New Client Screen" << endl;
	cout << "-----------------------------------" << endl;
	cout << "Add New Client: " << endl;

	while (loop)
	{
		cout << "Enter AccountNumber ? ";
		cin >> Client.AccountNumber;

		while (search(vClients, Client.AccountNumber)) // إذا كان الحساب موجودًا بالفعل
		{
			cout << "Client [" << Client.AccountNumber << "] already exists, Enter another Account Number";
			cin >> Client.AccountNumber;
		}
		cout << "Enter PinCode ? ";
		cin >> Client.PinCode;

		cout << "Enter Name ? ";
		cin >> Client.Name;

		cout << "Enter Phone ? ";
		cin >> Client.Phone;

		cout << "Enter AccountBalance ? ";
		cin >> Client.AccountBalance;

		vClients.push_back(Client);  //push in vector

		cout << "Client Added Successfully , do you want add more ? Y/N ";
		cin >> more;

		if (tolower(more) == 'n')
		{
			loop = false;
			cout << "Press any key to go back to main menue...";
			return vClients;
		}
	}
	Write_File(FileName, vClients, ios::out); //عشان يكتبهم في الملف
	return vClients;
}

void Print_Card(sClients Client)
{
	cout << "\n\n The Following Client Details : " << endl;
	cout << "-----------------------------------" << endl;
	cout << " AccountNumber:" << Client.AccountNumber << endl;
	cout << " PinCode       :" << Client.PinCode << endl;
	cout << " Name          :" << Client.Name << endl;
	cout << " Phone         :" << Client.Phone << endl;
	cout << " AccountBalance:" << Client.AccountBalance << endl;
	cout << "-----------------------------------" << endl;
}

vector<sClients>Update(vector<sClients>& vClients)
{
	sClients Client;
	char ask;
	
	cout << "-----------------------------------" << endl;
	cout << " Update Client Info Screen" << endl;
	cout << "-----------------------------------" << endl;

	cout << " Please Enter Account Number : " << endl;
	cin >> Client.AccountNumber;
	
	while (!search(vClients,Client.AccountNumber))
	{
		cout << "Client [" << Client.AccountNumber << "] already exists, Enter another Account Number";
		cin >> Client.AccountNumber;

	}
	for (sClients& c : vClients) // ال& مهمه عشان يحصل التعديل على الداتا 
	{
		if (c.AccountNumber == Client.AccountNumber)
		{
			Print_Card(c); //هبعت السي بتاع العميل الي واقفين عليه ف اللوب دلوقتي

			cout << "Are You Sure You Want Update This Client? Y/N ";
			cin >> ask;

			if (tolower(ask) == 'y')
			{
				cout << "Enter PinCode ? ";
				cin >> c.PinCode;

				cout << "Enter Name ? ";
				cin >> c.Name;

				cout << "Enter Phone ? ";
				cin >> c.Phone;

				cout << "Enter AccountBalance ? ";
				cin >> c.AccountBalance;

				break;
			}
			else
			{
				cout << "Update Canceled!" << endl;
				return vClients;
			}
		}
	}
	Write_File(FileName, vClients, ios::out);

	cout << "Client Update Succsessfully";

	return vClients;
}

vector <sClients>Delete_Client(vector<sClients>& vClients)
{
	string Acc;
	char del;

	cout << "-----------------------------------" << endl;
	cout << "Delete Client Screen" << endl;
	cout << "-----------------------------------" << endl;

	cout << "Please Enter AccountNumber ? ";
	cin >> Acc;

	if (!search(vClients, Acc)) // = false
	{
		cout << "Client with Account Number (" << Acc << ") is Not Found ";

		return vClients;
	}
	else
	{
		for (sClients& c : vClients)
		{
			if (c.AccountNumber == Acc)
			{
				Print_Card(c); //هبعت السي بتاع العميل الي واقفين عليه ف اللوب دلوقتي

				break;
			}
		}
	}
	cout << "Are you sure to Delete this Client Y/N ? ";
	cin >> del;

	if (tolower(del) == 'y')
	{

		for (sClients& c : vClients)
		{
			if (c.AccountNumber == Acc)
			{
				c.Mark = true;
				break;
			}
		}
		cout << "Client Delete Successfully.";
	}

	else if (del == 'N' || del == 'n')
	{
		cout << "Press any key to go back to main menue...";
		return vClients;
	}

	Write_File(FileName, vClients, ios::out);

	return vClients;
}

void Find(vector<sClients> vClients)
{
	sClients Client;
	string AccountNumber;

	cout << "-----------------------------------" << endl;
	cout << " Find Client Screen" << endl;
	cout << "-----------------------------------" << endl;

	cout << " Please Enter Account Number : " << endl;
	cin >> AccountNumber;

	if (!search(vClients, AccountNumber))
	{
		cout << "Client with Account Number (" << AccountNumber << ") is Not Found ";
	}
	else
	{
		for (sClients c : vClients)
		{
			if (c.AccountNumber == AccountNumber)
			{
				Print_Card(c);
				break;
			}
		}
	}
}

void Exit()
{
	cout << "-----------------------------------" << endl;
	cout << "Program Ends :-)" << endl;
	cout << "-----------------------------------" << endl;

	exit(0);
}

void Show(vector<sClients> vClients)
{
	int count = 0;
	for (sClients c : vClients)
	{
		count++;
	}

	cout << " Client List (" << count << ") Client(s). " << endl;
	cout << "--------------------------------------------------------------------------------------------------" << endl;
	cout << left << setw(20) << "| AccountNumber"
		<< left << setw(20) << "| PinCode"
		<< left << setw(20) << "| Name"
		<< left << setw(20) << "| Phone"
		<< left << setw(20) << "| AccountBalance" << endl;
	cout << "--------------------------------------------------------------------------------------------------" << endl;

	for (sClients c : vClients)
	{
		cout << left << setw(20) << "| " + c.AccountNumber
			<< left << setw(20) << "| " + c.PinCode
			<< left << setw(20) << "| " + c.Name
			<< left << setw(20) << "| " + c.Phone
			<< left << setw(20) << "| " + to_string(c.AccountBalance) << endl;
	}
}

//// - 2 -////

void GoBackToMainMenu()
{
	cout << "\n\nPress Enter to go back to Main Menu...";

	cin.ignore(); // يخلص أي input فاصل
	cin.get();    // ينتظر Enter
}

vector<sClients>Deposit(vector<sClients>& vClients)
{

	sClients Client;
	bool found = false;
	int Deposit_Amount = 0;
	char ask = ' ';

	cout << "-----------------------------------" << endl;
	cout << " Deposit Screen " << endl;
	cout << "-----------------------------------" << endl;

	do
	{
		cout << "Please Enter Account Number: ";
		cin >> Client.AccountNumber;

		// دور على الحساب في اللستة
		for (sClients& c : vClients)
		{
			if (c.AccountNumber == Client.AccountNumber)
			{
				found = true;
				Print_Card(c);
				break;
			}
		}

		if (!found)
		{
			cout << "Client Not Found. Try Again." << endl;
		}

	} while (!found); // كرر المحاولة طالما لسه ما لقيناش الحساب


	cout << "Please Enter Deposit Amount ?";
	cin >> Deposit_Amount;
	cout << "Are you sure you want perform this Transactions ? Y/N ?";
	cin >> ask;

	if (tolower(ask) == 'y')
	{
		for (sClients& c1 : vClients)
		{
			if (c1.AccountNumber == Client.AccountNumber)
			{

				c1.AccountBalance += Deposit_Amount;
				break;
			}
			cout << "Deposit Successful! New Balance = " << c1.AccountBalance << endl;
		}
	}

	Write_File(FileName, vClients, ios::out); //عشان يكتبهم في الملف
	return vClients;
}

void TotalBalances(vector<sClients>& vClients)
{
	double count = 0;

	for (sClients c : vClients)
	{
		count += c.AccountBalance;
	}

	Show(vClients);
	cout << "\n\n" << setw(70) << right << "Total Balances = " << count << endl;

}

vector<sClients>WithDraw(vector<sClients>& vClients)
{
	sClients Client;
	bool found = false;
	double whithdraw_Amount = 0;
	char ask = ' ';

	cout << "-----------------------------------" << endl;
	cout << " WithDraw Screen " << endl;
	cout << "-----------------------------------" << endl;

	do
	{
		cout << "Please Enter Account Number: ";
		cin >> Client.AccountNumber;

		// دور على الحساب في اللستة
		for (sClients& c : vClients)
		{
			if (c.AccountNumber == Client.AccountNumber)
			{
				found = true;
				Print_Card(c);
				break;
			}
		}
		if (!found)
		{
			cout << "Client Not Found. Try Again." << endl;
		}

	} while (!found); // كرر المحاولة طالما لسه ما لقيناش الحساب


	cout << "Please Enter WithDraw Amount ?";
	cin >> whithdraw_Amount;


	for (sClients& c1 : vClients)
	{
		if (c1.AccountNumber == Client.AccountNumber)
		{
			while (whithdraw_Amount > c1.AccountBalance)
			{
				cout << "\n\n Amount Exceeds the balance,you can whithdraw up to :" << c1.AccountBalance << endl;
				cout << "Please Enter another Amount ?";
				cin >> whithdraw_Amount;

			}
			if (whithdraw_Amount <= c1.AccountBalance)
			{
				cout << "are you sure you want perfrom this Transactions? Y/N ?";
				cin >> ask;

				if (tolower(ask) == 'y')
				{
					c1.AccountBalance -= whithdraw_Amount;

					Write_File(FileName, vClients, ios::out); //عشان يكتبهم في الملف

					cout << "whithdraw Successful";

					return vClients;
				}

				else if (tolower(ask) == 'n')
				{
					cout << "Transaction canceled." << endl;
					return vClients;
				}
			}
		}
	}
}

void MainMenue(vector<sClients>& vClients); //just definition

void Transactions(vector<sClients>&vClients)
{
	int choice = 0;

	system("cls"); //clean

	cout << "-----------------------------------" << endl;
	cout << " Transactions Menue Screen " << endl;
	cout << "-----------------------------------" << endl;


	cout << "[1] Deposit." << endl;
	cout << "[2] WithDraw." << endl;
	cout << "[3] TotalBalances." << endl;
	cout << "[4] MainMenue." << endl;
	cout << "-----------------------------------" << endl;

	cout << "choose what do you want do [1 to 6]? " << endl;
	cin >> choice;
	
	system("cls");  //clean

	switch (choice)
	{
	case 1 :
		vClients = Deposit(vClients);
		GoBackToMainMenu();

		break;
	
	case 2 :
		vClients = WithDraw(vClients);
		GoBackToMainMenu();

		break;
		
	case 3 :
		TotalBalances(vClients);
		GoBackToMainMenu();

		break;
		
	case 4 :
		MainMenue(vClients);
		
		break;


	default:
		cout << "\n❌ Invalid choice, please enter a number between 1 and 4.\n";

		break;
	}
}

void MainMenue(vector<sClients> &vClients)
{	
	int choice;

	while (true)
	{
		system("cls"); // تنظيف الشاشة عند بداية كل دورة

		cout << "-----------------------------------" << endl;
		cout << " Main Menue Screen " << endl;
		cout << "-----------------------------------" << endl;

		cout << "[1] show Client List." << endl;
		cout << "[2] ADD New Client." << endl;
		cout << "[3] Delete Client." << endl;
		cout << "[4] Update Client." << endl;
		cout << "[5] Find Client." << endl;
		cout << "[6] Transactions. " << endl;
		cout << "[7] Exit. " << endl;
		cout << "-----------------------------------" << endl;

		cout << "choose what do you want do [1 to 6]? " << endl;
		cin >> choice;

		system("cls"); // تنظيف الشاشة بعد الاختيار
		switch (choice)
		{
		case 1:
		    Show(vClients);
			GoBackToMainMenu();

			break;
		case 2:
			vClients = Add(vClients);
			GoBackToMainMenu();

			break;

		case 3:
			vClients = Delete_Client(vClients);
			GoBackToMainMenu();


			break;

		case 4:
			vClients = Update(vClients);
			GoBackToMainMenu();

			break;

		case 5:
			Find(vClients);
			GoBackToMainMenu();

			break;
		case 6:			
		Transactions(vClients);
			break;
			
		case 7:
			Exit();

			break;

		default:
			cout << "\n❌ Invalid choice, please enter a number between 1 and 7.\n";
		}
	}
}

int main()
{
	vector<sClients> vClients = Read_File( FileName, ios::in);

	MainMenue(vClients);
}

