#ifndef CUSTOMER_H
#define CUSTOMER_H
#include<iostream>
#include<string>
#include<vector>
#include<conio.h>
#include<sstream>
#include<ctime>
#include<cmath>
#include"Utility.h"
#include"Payment.h"
using namespace std;
class Customer{
	protected:
	int qty;
	double amount_paid;
	double change_returned;
	int choice;
	string getCurrentTime() {
    time_t now = time(0);
    tm *ltm = localtime(&now);          
    char buffer[30];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", ltm);  
    return string(buffer);
	}
	public:
	virtual	void display_menu()
	{bool exit=false;
	Utility u1;
		do{cout<<"\nWelcome! What would you like to eat\n\n";
		ifstream fin;
		vector<string>real;
		string line;
		fin.open("Inventory.txt");
		while(getline(fin,line))
		{real.push_back(line);}
		fin.close();
		cout<<left<<setw(20)<<"ID"<<left<<setw(20)<<"Name"<<left<<setw(20)<<"Price"<<left<<setw(20)<<"Quantity"<<endl<<endl;
		for(int i=0;i<real.size();i++)
		cout<<real[i]<<endl;
		u1.inputID_C(choice);
		u1.inputqty(qty);
		int index=u1.find(choice,"Inventory.txt");
		string nline=real[index];
		istringstream iss(nline);
		int id,Qty;
        string uname;
        double price;
        if(iss>>id>>uname>>price>>Qty)
        {
        	if(qty>Qty)
        	{
        		cout<<"\nNOT ENOUGH STOCK";
        		system("cls");
        		char t;
        		cout<<"\nPress any key to continue";
        		t=getch();
        		display_menu();
			}
			if(qty<=Qty)
			{
				Qty-=qty;
			}
			ostringstream oss;
			oss<<left<<setw(20)<<id<<left<<setw(20)<<uname<<left<<setw(20)<<price<<left<<setw(20)<<Qty;
			real[index]=oss.str();
		}
		ofstream fout("Inventory.txt");
		for(int i=0;i<real.size();i++) 
		{
			fout<<real[i]<<endl;
		}
		fout.close();
		system("cls");
		double amount=qty*price;
		cout<<"\nYour total is : "<<amount<<endl;
		bool FIND_OUT=false;
		cout<<"\nHow Would You Like To Pay : \n[1] Cash\n[2] PayPal\n[3] Bank Transfer";
		char desicion=getch();
		bool EXIT=false;
		do{
		switch(desicion){
			case'1':{
				paymentMethod * m1;
				m1=new CashPayment;
				m1->setAmount(amount);
				amount=m1->AfterTax();
				delete m1;
				EXIT=false;
				break;
			}
			case '2':{
				paymentMethod * m1;
				m1=new PayPalPayment;
				m1->setAmount(amount);
				amount=m1->AfterTax();
				delete m1;
				EXIT=false;
				break;
			}
			case '3':{
				paymentMethod * m1;
				m1=new BankTransfer;
				m1->setAmount(amount);
				amount=m1->AfterTax();
				delete m1;
				EXIT=false;
				break;
			}
			default:{
				cout<<"\nChoice not recognized";
				cout<<"\nPlease try again";
				cout<<"\nPress any key to continiue";
				char t=getch();
				system("cls");
				EXIT=true;
				break;
			}
		}
	}while(EXIT);
	cout<<"\nTotal After Tax : "<<amount;
		do
		{cout<<"\nEnter the amount youd like to pay : ";
		cin>>amount_paid;
		if(amount<amount_paid)
		{
			change_returned=amount_paid-amount;
			cout<<"\nYour change "<<change_returned;
			cout<<"\npress any key to continiue";
			char t=getch();
			FIND_OUT=false;
		}
		else if(amount>amount_paid)
		{
			cout<<"\nInSufficient Amount \nPlease try again\nPRESS ANY KEY TO CONTINUE";
			char t=getch();
			system("cls");
			FIND_OUT=true;
		}
		else if(cin.fail())
		{
		cout<<"\nInvalid input \nKindly try again\nPress any key to continiue";
		char t=getch();
		FIND_OUT=true;
		system("cls");}
		else
		{FIND_OUT=false;
		change_returned=0;}
	}while(FIND_OUT);
	fout.open("Transactions.txt",ios::app);
	fout<<left<<setw(20)<<amount<<left<<setw(20)<<amount_paid<<left<<setw(20)<<change_returned<<getCurrentTime()<<endl;
	fout.close();
	cout<<"\nWould you like to order anything else?\n[y/n]";
	char option=getch();
	if(option=='n'||option=='N')
	exit=true;
	else
	exit=false;
	system("cls");}while(!exit);
	system("cls");
	if (amount_paid>8000)
	{
		cout<<"\nCongratulations!!\n You have proven to be an amazing customer of our humble brand\nTo show our gratitude we'd like to offer you a premium membership \nwhich allows you to enjoy various perks like discounts";
		int code;
		int holder;
		srand(time(NULL));
		for(int i=0;i<4;i++)
		{
			holder=(rand()%9);
			holder*=pow(10,i);
			code+=holder;
		}
		cout<<"\nHere is your special code : "<<code;
		ofstream Fout;
		Fout.open("VIP.txt",ios::app);
		Fout<<code<<endl;
		Fout.close();
		char t;
		cout<<"\nPress any key to continiue : ";
	}
	cout<<"\nThank you for your pateronage\nDo come Again";
}
};
#endif