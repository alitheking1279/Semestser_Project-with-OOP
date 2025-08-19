#ifndef MENU_H
#define MENU_H
#include"Admin.h"
#include"Customer.h"
#include"VIP.h"
#include"Staff.h"
#include<iostream>
#include<conio.h>
using namespace std;
class Main_Menu{
	Administrator a1;
	Staff s1;
	Customer c1;
	VIP v1;
	public:
	void main_menu()
	{
		cout<<"\nWho's using the system : ";
		cout<<"\n[1]Admin\n[2]Staff\n[3]Customer";
		char t=getch();
		system("cls");
		switch(t)
		{
			case'1':{
				int tries=5;
				bool lose=false;
				do{
				cout<<"\nEnter the pin code : ";
				int pin;
				cin>>pin;
				if(pin==177173)
				{
					a1.main_menu();
					lose=false;
					break;
				}
				else 
				{
				cout<<"\nWrong pin please try again !!";
				tries--;
				system("cls");
				lose=true;}
			}while(lose);
				break;
			}
		case '2':{
				int tries=5;
				bool lose=false;
				do{
				if(s1.login())
				{
					system("cls");
					s1.main_menu();
					lose=false;
					break;
				}
				else 
				{
				cout<<"\nWrong pin please try again !!";
				tries--;
				system("cls");
				lose=true;}
			}while(lose);
			break;
		}
		case '3':{
			cout<<"\nEnter pin for an icy surprise : ";
			if(v1.login())
			{
				system("cls");
				v1.display_menu();
				break;
			}
			else
			{system("cls");
			c1.display_menu();}
			break;
		}
		default:{
			cout<<"\nInvalid Input !!";
			cout<<"\nPress any key to continue";
			char t=getch();
			system("cls");
			main_menu();
			break;
		}
		}
	}
};
#endif