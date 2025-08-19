#ifndef STAFF_H
#define STAFF_H
#include<iostream>
#include"Utility.h"
#include<conio.h>
#include<vector>
#include<sstream>
#include<fstream>
#include<string>
using namespace std;
class Staff{
	private:
	int item_id;
	string item_name;
	double price;
	int quantity;
	
	void add_Items()
	{
		Utility u1;
		u1.inputID_A(item_id);
		cin.clear();
		while(u1.checkDuplication(item_id,"Inventory.txt"))
		{
			cout<<"\nEntry already exists , please try again \npress any key to continiue";
			char t=getch();
			system("cls");
			u1.inputID_A(item_id);
		}
		cin.ignore(numeric_limits<streamsize>::max(),'\n');
		cout<<"\nEnter the name of the item : ";
		getline(cin,item_name);
		u1.inputMoneyC(price);
		u1.inputqty(quantity);
		ofstream fout;
		fout.open("Inventory.txt",ios::app);
		fout<<left<<setw(20)<<item_id<<left<<setw(20)<<item_name<<left<<setw(20)<<price<<left<<setw(20)<<quantity<<endl;
		fout.close();
	}
	void remove_Items()
	{
		Utility u1;
		vector<string> records;
		string line;
		u1.inputID_A(item_id);
		while(!u1.isWithinRange(item_id,"Inventory.txt"))
		{
			cout<<"\nEntry does not exist, please try again\npress any key to continiue";
			char t=getch();
			system("cls");
			u1.inputID_A(item_id);
		}
		int index=u1.find(item_id,"Inventory.txt");
		ifstream fin;
		fin.open("Inventory.txt");
		while(getline(fin,line))
		{
			records.push_back(line);
		}
		fin.close();
		ofstream fout;
		fout.open("Inventory.txt");
		for(int i=0;i<records.size();i++)
		{
			if(i!=index)
			fout<<records[i]<<endl;
		}
		fout.close();
	}
	void display_all()
	{
		vector<string>real;
		string line;
		ifstream fin;
		fin.open("Inventory.txt");
		while(getline(fin,line))
		{
			real.push_back(line);
		}
		fin.close();
		cout<<left<<setw(20)<<"ID"<<left<<setw(20)<<"Name"<<left<<setw(20)<<"Price"<<left<<setw(20)<<"Quantity"<<endl<<endl;
		for(int i=0;i<real.size();i++)
		cout<<real[i]<<endl;
	}
	void edit_item()
	{
		vector<string>real;
		string line;
		string nline;
		ifstream fin;
		Utility u1;
		u1.inputID_A(item_id);
		while(!u1.isWithinRange(item_id,"Inventory.txt"))
		{
			cout<<"\nEntry does not exist, please try again\npress any key to continiue";
			char t=getch();
			system("cls");
			u1.inputID_A(item_id);
		}
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(),'\n');
		int index=u1.find(item_id,"Inventory.txt");
		ofstream fout;
		cout<<"\nEnter the Name of the item : ";
		getline(cin,item_name);
		u1.inputMoneyC(price);
		u1.inputqty(quantity);
		ostringstream oss;
		oss<<left<<setw(20)<<item_id<<left<<setw(20)<<item_name<<left<<setw(20)<<price<<left<<setw(20)<<quantity;
		nline=oss.str();
		fin.open("Inventory.txt");
		while(getline(fin,line))
		{
			real.push_back(line);
		}
		fin.close();
		fout.open("Inventory.txt");
		for(int i=0;i<real.size();i++)
		{
			if(i!=index)
			fout<<real[i]<<endl;
			else
			fout<<nline<<endl;
		}
		fout.close();
	}
	public:	
	bool login()
	{
	vector<string> check;
	string line;
	int id;
	string username;
	string password;
	ifstream fin;
	fin.open("Administration.txt");
	while(getline(fin,line))
	{
		check.push_back(line);
	}
	fin.close();
	Utility u1;
	u1.inputID_E(id);
	cin.clear();
	cin.ignore(numeric_limits<streamsize>::max(),'\n');
	cout<<"\nEnter your username : ";
	getline(cin,username);
	cout<<"\nEnter your password : ";
	getline(cin,password);
	ofstream fout;
	ostringstream oss;
	oss<<left<<setw(20)<<id<<left<<setw(20)<<username<<left<<setw(20)<<password;
	string result=oss.str();
	check.shrink_to_fit();
	for(int i=0;i<check.size();i++)
	{
		if(result==check[i])
		{return true;}
	}
	return false;

}
void Specific()
{
	Utility u1;
	u1.inputID_A(item_id);
	int index=u1.find(item_id,"Inventory.txt");
	ifstream fin;
	fin.open("Inventory.txt");
	string record;
	vector<string> tracer;
	while(getline(fin,record))
	{
		tracer.push_back(record);
	}
	cout<<left<<setw(20)<<"ID"<<left<<setw(20)<<"Name"<<left<<setw(20)<<"Price"<<left<<setw(20)<<"Quantity"<<endl<<endl;
	cout<<tracer[index];
}
void main_menu()
	{	
		char trash,t;
		bool exit=false;
		while(!exit){
		cout<<"\nWelcome to the main menu\nWhat would you like to do : ";
		cout<<"\n[1] Add Item To inventory";
		cout<<"\n[2] Remove Item From Inventory";
		cout<<"\n[3] Display Items From Inventory";
		cout<<"\n[4] Edit Items From Inventory";
		cout<<"\n[5] View a specicific Item from the Inventory";
		cout<<"\n[6] Exit"<<endl;
		trash=getch();
		switch (trash){
			case '1':{
				add_Items();
				cout<<"\npress any key to continue";
				t=getch();
				system("cls");
				break;
			}
			case '2':{
				remove_Items();
				cout<<"\npress any key to continue";
				t=getch();
				system("cls");
				break;
			}
			case '3':{
				cout<<"\n";
				display_all();
				cout<<"\npress any key to continue";
				t=getch();
				system("cls");
				break;
			}
			case '6':{
				exit=true;
				cout<<"\nGoodbye";
				break;
			}
			case '5':{
				Specific();
				cout<<"\npress any key to continue";
				t=getch();
				system("cls");
				break;
				break;
			}
			case '4':{
				edit_item();
				cout<<"\npress any key to continue";
				t=getch();
				system("cls");
				break;
			}
		default:{cout<<"\nInvalid Input\nPlease Try Again\nPress any key to continiue";
		char t=getch();
		system("cls");
			break;
		}
		}
		}
	}

};
#endif