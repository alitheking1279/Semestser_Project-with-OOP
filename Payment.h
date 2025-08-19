#ifndef PAYMENT_H
#define PAYMENT_H
#include<iostream>
using namespace std;
class paymentMethod{
	protected:
	double amount;
	public:
	void setAmount(double amount)
	{
		this->amount=amount;
	}
	virtual	double AfterTax()=0;
};
class PayPalPayment:public paymentMethod{
	double AfterTax()
	{
		amount*=(1+0.005);
		return amount;
	}
};
class BankTransfer:public paymentMethod{
	double AfterTax()
	{
		amount*=(1+0.008);
		return amount;
	}
};
class CashPayment:public paymentMethod{
	double AfterTax()
	{
		amount*=(1+0.003);
		return amount;
	}
};
#endif