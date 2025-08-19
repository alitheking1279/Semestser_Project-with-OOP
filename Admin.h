#ifndef ADMIN_H
#define ADMIN_H
#include<iostream>
#include"Utility.h"
#include<conio.h>
#include<vector>
#include<sstream>
#include<fstream>
#include<iomanip>
#include<string>
using namespace std;
class Administrator{
	string username;
	int user_id;
	string password;
	string name;
	string designation;
	double salary;
	public:		
	
	void add_user()
	{
		Utility u1;
		u1.inputID_A(user_id);
		while(u1.checkDuplication(user_id,"Administration.txt"))
		{
			cout<<"\nEntry already Exists , Please Try again\npress any key to continiue";
			char t=getch();
			system("cls");
			u1.inputID_A(user_id);
		}
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(),'\n');
		cout<<"\nEnter the username of new member : ";
		getline(cin,username);
		cout<<"\nEnter the password : ";
		getline(cin,password);
		ofstream fout;
		fout.open("Administration.txt",ios::app);
		fout<<left<<setw(20)<<user_id<<left<<setw(20)<<username<<left<<setw(20)<<password<<endl;
		fout.close();
		cout<<"\nEnter name of the employee : ";
		getline(cin,name);
		cout<<"\nEnter the designation of employee : ";
		getline(cin,designation);
		u1.inputMoneyE(salary);
		fout.open("Employee.txt",ios::app);
		fout<<left<<setw(20)<<user_id<<left<<setw(20)<<name<<left<<setw(20)<<designation<<left<<setw(20)<<salary<<left<<setw(20)<<endl;
		fout.close();
	}
	
	void remove_user()
	{
		int temp;int index;
		vector<string> real;
		string record;
		Utility u1;
		u1.inputID_A(user_id);
		while(!u1.isWithinRange(user_id,"Administration.txt"))
		{
			cout<<"\nEntry does not exist, please try again\npress any key to continiue";
			char t=getch();
			system("cls");
			u1.inputID_A(user_id);
		}
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(),'\n');
		index=u1.find(user_id,"Administration.txt");
		ifstream fin;
		fin.open("Administration.txt");
		while(getline(fin,record))
		{
			real.push_back(record);
		}
		fin.close();
		ofstream fout;
		fout.open("Administration.txt");
		real.shrink_to_fit();
		for(int i=0;i<real.size();i++)
		if(index!=i)
		fout<<real[i]<<endl;
		fout.close();
		real.clear();
		index=u1.find(user_id,"Employee.txt");
		fin.open("Employee.txt");
		while(getline(fin,record))
		{
			real.push_back(record);
		}
		fin.close();
		fout.open("Employee.txt");
		for(int i=0;i<real.size();i++)
		if(i!=index)
		fout<<real[i]<<endl;
		fout.close();
	}
	void display_AData()
{
	vector<string> Display;
	fstream fin;
    fin.open("Administration.txt");
    string line;
    while (getline(fin,line))
    Display.push_back(line);
	fin.close();
	cout<<left<<setw(20)<<"ID"<<left<<setw(20)<<"Username"<<left<<setw(20)<<"Password"<<endl<<endl;
	for (int i = 0; i < Display.size(); i++)
      cout<< Display[i] << endl;
}
void display_BData()
{
	vector<string> Display;
	Utility u1;
	fstream fin;
    fin.open("Employee.txt");
    string line;
    while (getline(fin,line))
    Display.push_back(line);
	fin.close();
	cout<<left<<setw(20)<<"ID"<<left<<setw(20)<<"Name"<<left<<setw(20)<<"Designation"<<left<<setw(20)<<"Salary"<<left<<setw(20)<<endl;
	for (int i = 0; i < Display.size(); i++)
      cout<< Display[i] << endl;
}
void findE()
{
	Utility u1;
	u1.inputID_A(user_id);
	int index=u1.find(user_id,"Employee.txt");
	ifstream fin;
	fin.open("Employee.txt");
	string record;
	vector<string> tracer;
	while(getline(fin,record))
	{
		tracer.push_back(record);
	}
	cout<<left<<setw(20)<<"ID"<<left<<setw(20)<<"Name"<<left<<setw(20)<<"Designation"<<left<<setw(20)<<"Salary"<<left<<setw(20)<<endl;
	cout<<tracer[index];
}
void findL(){

	Utility u1;
	u1.inputID_A(user_id);
	int index=u1.find(user_id,"Administration.txt");
	ifstream fin;
	fin.open("Administration.txt");
	string record;
	vector<string> tracer;
	while(getline(fin,record))
	{
		tracer.push_back(record);
	}
	cout<<left<<setw(20)<<"ID"<<left<<setw(20)<<"Username"<<left<<setw(20)<<"Password"<<endl<<endl;
	cout<<tracer[index];
}
void viewTransaction()
{
	string record;
	vector<string> Tracer;
	ifstream fin;
	fin.open("Transactions.txt");
	while(getline(fin,record))
	{
		Tracer.push_back(record);
	}
	cout<<left<<setw(20)<<"Total"<<left<<setw(20)<<"Paid Amount"<<left<<setw(20)<<"Change Returned"<<left<<setw(20)<<"TimeStamp"<<endl<<endl;
	for(int i=0;i<Tracer.size();i++)
	cout<<Tracer[i]<<endl;
	}
	void main_menu()
	{	
		char trash,t;
		system("cls");
		bool exit=false;
		while(!exit){
		cout<<"\nWelcome to the main menu\nWhat would you like to do : ";
		cout<<"\n[1] Add user";
		cout<<"\n[2] Remove user";
		cout<<"\n[3] Display accounts data";
		cout<<"\n[4] Display employee data";
		cout<<"\n[5] View a specific employee's data";
		cout<<"\n[6] View a specific employee's login credentials ";
		cout<<"\n[7] View Transaction Log";
		cout<<"\n[8] EXIT"<<endl;
		trash=getch();
		switch (trash){
			case '1':{
				add_user();
				cout<<"\npress any key to continue";
				t=getch();
				system("cls");
				break;
			}
			case '2':{
				remove_user();
				cout<<"\npress any key to continue";
				t=getch();
				system("cls");
				break;
			}
			case '3':{
				cout<<"\n";
				display_AData();
				cout<<"\npress any key to continue";
				t=getch();
				system("cls");
				break;
			}
			case '8':{
				exit=true;
				cout<<"\nGoodBye";
				break;
			}
			case '4':{
				display_BData();
				cout<<"\npress any key to continue";
				t=getch();
				system("cls");
				break;
			}
			case '5':{
				cout<<"\n";
				findE();
				cout<<"\npress any key to continue";
				t=getch();
				system("cls");
				break;
			}
			case '6':{
				cout<<"\n";
				findL();
				cout<<"\npress any key to continue";
				t=getch();
				system("cls");
				break;
			}
			case '7':{
				cout<<"\n";
				viewTransaction();
				cout<<"\npress any key to continue";
				t=getch();
				system("cls");
				break;
			}
			
		default:{cout<<"\nInvalid Input\nPlease Try Again\nPress any key to continiue";
		char t=getch();system("cls");
			break;
		}
		}
		}
	}
	
};
#endif