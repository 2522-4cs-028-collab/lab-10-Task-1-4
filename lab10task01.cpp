#include<iostream>
#include<string>
using namespace std;


class ModelBankAccount{
	
	
	string owner;
	double balance;
	public:
		
		ModelBankAccount(string ow , int b){
			owner = ow;
		    balance = b;
		}
		
		
		bool deposit(double amount) {
			
       if(amount > 0) {
        balance = balance + amount;
        return true;
        }
    return false;
}
		
		bool withdraw(double amount) {
    if(amount > 0 && amount <= balance) {
        balance = balance - amount;
        return true;
    }
    return false;
}

   string getOwner(){
   	 return owner;
   }


    double getBalance(){
   	 return balance;
   }
   
};


class AccountView {

public:

    int showMenu() {
        int choice;

        cout<<"\n===== BANK MENU =====" <<endl;
        cout<<"1. Deposit" <<endl;
        cout<<"2. Withdraw" <<endl;
        cout<<"3. Show Balance" <<endl;
        cout<<"4. Exit" <<endl;
        cout << "Enter your choice: ";
        cin >> choice;

        return choice;
    }

    double askAmount() {
        double amount;

        cout<<"Enter amount: ";
        cin>>amount;
        return amount;
    }

    void showBalance(string owner, double balance) {
        cout<<"\nAccount Owner: "<<owner<<endl;
        cout<<"Current Balance: "<<balance<<endl;
    }

    void showMessage(string message) {
        cout<<message<<endl;
    }
};

class AccountController {

    private:
        ModelBankAccount &model;
        AccountView &view;

    public:

        AccountController(ModelBankAccount &m, AccountView &v)
            : model(m), view(v) {
        }

        void run() {

            int choice;
            double amount;

            do {
                choice=view.showMenu();

                switch(choice) {

                    case 1:
                        amount=view.askAmount();

                        if(model.deposit(amount)) {
                            view.showMessage("Deposit Successful!");
                        }
                        else {
                            view.showMessage("Invalid Amount!");
                        }
                        break;

                    case 2:
                        amount=view.askAmount();

                        if(model.withdraw(amount)) {
                            view.showMessage("Withdrawal Successful!");
                        }
                        else {
                            view.showMessage("Insufficient Balance or Invalid Amount!");
                        }
                        break;

                    case 3:
                        view.showBalance(model.getOwner(), model.getBalance());
                        break;

                    case 4:
                        view.showMessage("Thank you for using our bank!");
                        break;

                    default:
                        view.showMessage("Invalid Choice!");
                }

            } while(choice != 4);
        }
};

int main() {

    ModelBankAccount model("Umer", 5000);
    AccountView view;
    AccountController controller(model, view);
    controller.run();

    return 0;
}
