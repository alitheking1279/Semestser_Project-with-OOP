#ifndef VIP_H
#define VIP_H
#include"Customer.h"
#include"Utility.h";
#include"Payment.h"
#include<conio.h>
#include<vector>
#include<sstream>
#include<fstream>
#include<string>
#include<ctime>
#include<cmath>
class VIP:public Customer{
	const double discount=0.25;
	public:
	bool login()
	{
	cout<<"\nEnter the 4 digit code : ";
	int code=0;
	cin>>code;
	vector<int> check;
	int tracer;
	ifstream fin;
	fin.open("VIP.txt");
	while(fin>>tracer){
		check.push_back(tracer);
	}
	fin.close();
	for(int i=0;i<check.size();i++)
	{
		if(check[i]==code)
		return true;
	}
	return false;
	}
	void  display_menu() override
	{bool exit=false;
		do{cout<<"\nWelcome! Esteemed guest\n What would you like to eat\n\n";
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
		Utility u1;         
		bool check=false;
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
		double amount=qty*price;
		cout<<"\nYour total is : "<<amount;
		amount*=(1-discount);
			system("cls");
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
		cout<<"\nWith VIP privelages your amount is : "<<amount;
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
	system("cls");}
	while(!exit);
	system("cls");
	cout<<"\nThank you for your pateronage\nDo come Again";
}

};
#endif