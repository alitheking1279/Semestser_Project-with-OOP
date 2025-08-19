#ifndef UTILITY_H
#define UTILITY_H
#include<iostream>
#include<string>
#include<vector>
#include<conio.h>
#include<fstream>
#include<sstream>
#include<limits>
using namespace std;
class Utility{
	public:
int find(int Record,string filename)
{
   ifstream fin(filename);
    string line;
    int index = 0;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        istringstream iss(line);
        int id;
        string uname, pname; 
        if (iss>>id>>uname>>pname) {
            if (id == Record) {
                fin.close();
                return index;
            }
        }
        index++;
    }
    fin.close();
    return -1;
}
void inputID_A(int &a)
{
	bool check=false;
	   do{cout<<"\nEnter the id of the entry : ";
		cin>>a;
		if(cin.fail())
		{cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(),'\n');
		cout<<"\nINVALID INPUT!!\nPlease Try again\n\nPress Any Key To Continiue";
		char trash=getch();
		system("cls");
		check=true;}
		else
		check=false;
		}while(check);
}
void inputID_E(int &a)
{
	bool check=false;
	   do{cout<<"\nEnter your Employee id : ";
		cin>>a;
		if(cin.fail())
		{cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(),'\n');
		cout<<"\nINVALID INPUT!!\nPlease Try again\n\nPress Any Key To Continiue";
		char trash=getch();
		system("cls");
		check=true;}
		else
		check=false;
		}while(check);
}
void inputID_C(int &a)
{
	bool check=false;
	   do{cout<<"\nEnter the your choice : ";
		cin>>a;
		if(cin.fail())
		{cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(),'\n');
		cout<<"\nINVALID INPUT!!\nKindly Try again\n\nPress Any Key To Continiue";
		char trash=getch();
		system("cls");
		check=true;}
		else
		check=false;
		}while(check);
}
void inputMoneyE(double &pay)
{
	bool check=false;
		do{
		cout<<"\nEnter the pay of the employee : ";
		cin>>pay;
		if(cin.fail())
		{cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(),'\n');
		cout<<"\nINVALID INPUT!!\nPlease Try again\n\nPress Any Key To Continiue";
		char trash=getch();
		system("cls");
		check=true;}
		else
		check=false;}while(check);
}
void inputMoneyC(double &pay)
{
	bool check=false;
		do{
		cout<<"\nEnter the cost of the item : ";
		cin>>pay;
		if(cin.fail())
		{cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(),'\n');
		cout<<"\nINVALID INPUT!!\nPlease Try again\n\nPress Any Key To Continiue";
		char trash=getch();
		system("cls");
		check=true;}
		else
		check=false;}while(check);
}
bool checkDuplication(int id,string filename)
{
	int index=find(id,filename);
	if(index!=-1)
	return true;
	else 
	return false;
}
bool isWithinRange(int id,string filename)
{
	int index=find(id,filename);
	if(index!=-1)
	return true;
	else 
	return false;
}
void inputqty(int &qty)
{
	bool check=false;
	do
		{cout<<"\nEnter the amount of the item : ";
		cin>>qty;
		if(cin.fail())
		{char trash;
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(),'\n');
		check=true;
		cout<<"\nInvalid Input. Please try again!\npress any key to continiue";
		trash=getch();
		system("cls");
		}
		else
		check=false;}while(check);
}
	
};
#endif
