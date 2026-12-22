#include<iostream>
#include<string>
using namespace std;

class VendingMachine;

class NoCoinState;
class HasCoinState;
class DispenseState;
class SoldOutState;

class VendingState {
    public:
        virtual VendingState* insertCoin(VendingMachine* machine , int coin) = 0;
        virtual VendingState* selectItem(VendingMachine* machine) = 0;
        virtual VendingState* dispense(VendingMachine* machine) = 0;
        virtual VendingState* returnCoin(VendingMachine* machine) = 0;
        virtual VendingState* refill(VendingMachine* machine , int quantity) = 0;
        virtual string getStateName() = 0;
};

class VendingMachine {
    VendingState* currentState;
    int itemCount;
    int itemPrice;
    int insertedCoins;

    VendingState* noCoinState;
    VendingState* hasCoinState;
    VendingState* dispenseState;
    VendingState* soldOutState;

    public:
        VendingMachine(int itemCount , int itemPrice);

        void insertCoin(int coin);
        void selectItem();
        void dispense();
        void returnCoin();
        void refill(int quantity);

        void printStatus();

        VendingState* getNoCoinState() {
            return noCoinState;
        }

        VendingState* getHasCoinState() {
            return hasCoinState;
        }

        VendingState* getDispenseState() {
            return dispenseState;
        }

        VendingState* getSoldOutState() {
            return soldOutState;
        }

        int getItemCount() {
            return itemCount;
        }

        void decrementItemCount() {
            itemCount--;
        }

        void incrementItemCount(int count = 1) {
            itemCount += count;
        }

        int getInsertedCoin() {
            return insertedCoins;
        }

        void setInsertedCoin(int coin) {
            insertedCoins = coin;
        }

        void addCoin(int coin) {
            insertedCoins += coin;
        }

        int getPrice() {
            return this->itemPrice;
        }

        void setPrice(int itemPrice) {
            this->itemPrice = itemPrice;
        }

        ~VendingMachine() {
            delete noCoinState;
            delete hasCoinState;
            delete dispenseState;
            delete soldOutState;
        }
};

class NoCoinState : public VendingState {
    public :
        VendingState* insertCoin (VendingMachine* machine , int coin) override {
            machine->setInsertedCoin(coin);
            cout<<"Coin inserted, Current balance : RS " << coin << endl;
            return machine -> getHasCoinState();
        }

        VendingState* selectItem (VendingMachine* machine ) override {
            cout << "Please insert coin first ! " << endl;
            return machine -> getNoCoinState();
        }

        VendingState* dispense ( VendingMachine* machine) override {
            cout << "Please insert coin & select item first" << endl;
            return machine->getNoCoinState();
        }

        VendingState* returnCoin(VendingMachine* machine) override {
            cout << "No coin to return ! " << endl;
            return machine->getNoCoinState();
        }

        VendingState* refill(VendingMachine* machine , int quntity) override {
            cout << "Item refilling..." << endl;
            machine->incrementItemCount(quntity);
            return machine->getNoCoinState();
        }

        string getStateName() override {
            return "No Coin ";
        }
};

class HasCoinState : public VendingState {
    public:
        VendingState* insertCoin(VendingMachine* machine , int coin) override {
            machine->addCoin(coin);
            cout << "Coin added. Current balance : RS "<< machine->getInsertedCoin() << endl;
            return machine -> getHasCoinState();
        }

        VendingState* selectItem(VendingMachine* machine) override {
            if(machine->getInsertedCoin() >= machine->getPrice()) {
                cout << "Item Selected, Dispensing,,,," << endl;

                int change = machine -> getInsertedCoin() - machine->getPrice();
                if(change > 0){
                    cout << "Change returned : RS " << change << endl;
                }
                machine->setInsertedCoin(0);
                return machine->getDispenseState();
            }
            else {
                int needed = machine->getPrice() - machine->getInsertedCoin();
                cout << "Insufficient funds RS " << needed << " More. " << endl;
                return machine->getHasCoinState();
            }
        }

        VendingState* dispense(VendingMachine* machine) override {
            cout << "Please select an item first!" << endl;
            return machine->getHasCoinState();
        }

        VendingState* returnCoin(VendingMachine* machine) override {
            cout << " Coin returned : RS " << machine->getInsertedCoin() << endl;
            machine->setInsertedCoin(0);
            return machine->getNoCoinState();
        }

        VendingState* refill (VendingMachine* machine , int quantity) override {
            cout << " Can't refil in this state" << endl;
            return machine->getHasCoinState();
        }

        string getStateName() override {
            return "Has_Coin";
        }
};

class DispenseState : public VendingState {
    public :
    VendingState* insertCoin(VendingMachine* machine , int coin) override {
        cout << "Please wait , already dispensing item, coin returned RS :"<< coin << endl;
        return machine->getDispenseState();
    }

    VendingState* selectItem(VendingMachine* machine) override {
        cout << "Already dispensing item. Please wait." << endl;
        return machine->getDispenseState();
    }

    VendingState* dispense(VendingMachine* machine) override {
        cout << "Item dispensed !!" << endl;
        machine->decrementItemCount();

        if(machine->getItemCount() > 0) {
            return machine->getNoCoinState();
        }
        else {
            cout << "Machine is now sold out !" << endl;
            return machine->getSoldOutState();
        }
    }

    VendingState* returnCoin(VendingMachine* machine) override {
        cout << "Cannot return coin while dispensing item !" << endl;
        return machine->getDispenseState();
    }

    VendingState* refill(VendingMachine* machine , int quantity) override {
        cout << "can't refill in this state" << endl;
        return machine->getDispenseState();
    }

    string getStateName() override {
        return "Dispensing";
    }
};

class SoldOutState : public VendingState {
    public :
        VendingState* insertCoin(VendingMachine* machine , int coin) override {
            cout << "Machine is sold out. Coin returned: RS " << coin << endl;
            return machine->getSoldOutState();
        }

        VendingState* selectItem(VendingMachine* machine ) override {
            cout << "Machine is sold out !!" << endl;
            return machine->getSoldOutState();
        }

        VendingState* dispense(VendingMachine* machine ) override {
            cout << "Machine is sold out." << endl;
            return machine->getSoldOutState();
        }

        VendingState* returnCoin(VendingMachine* machine) override {
            cout << "Machine is sold out. No coin inserted" << endl;
            return machine->getSoldOutState();
        }

        VendingState* refill(VendingMachine* machine, int quantity) override {
            cout << "Item refilling..." << endl;
            machine->incrementItemCount(quantity);
            return machine->getNoCoinState();
        }

        string getStateName() override {
            return "Sold_Out";
        }
};

VendingMachine::VendingMachine(int itemCoint , int itemPrice) {
    this->itemCount = itemCoint;
    this->itemPrice = itemPrice;

    noCoinState = new NoCoinState();
    hasCoinState = new HasCoinState();
    dispenseState = new DispenseState();
    soldOutState = new SoldOutState();

    if(itemCount > 0)
        currentState = noCoinState;
    else 
        currentState = soldOutState;
}

void VendingMachine::insertCoin(int coin) {
    currentState = currentState->insertCoin(this , coin);
}

void VendingMachine::selectItem() {
    currentState = currentState->selectItem(this);
}

void VendingMachine::returnCoin() {
    currentState = currentState->returnCoin(this);
}

void VendingMachine::dispense() {
    currentState = currentState->dispense(this);
}

void VendingMachine::refill(int quntity) {
    currentState = currentState->refill(this , quntity);
}

void VendingMachine::printStatus() {
    cout << "-----Vending Machine Status-----"<<endl;
    cout <<"Item remaining : " << itemCount <<endl;
    cout<< "Inserted coin : RS " << insertedCoins << endl;
    cout << "Current status : " << currentState->getStateName() << endl << endl;
}

int main () {
    cout << "##### Water Bottle Vending MAchine ######" << endl;

    int itemCount = 2;
    int itemPrice = 20;

    VendingMachine machine(itemCount , itemPrice);
    machine.printStatus();

    cout << "1. trying to select item without coin" << endl;
    machine.selectItem();
    machine.printStatus();

    cout << "2. inserting coin" << endl;
    machine.insertCoin(10);
    machine.printStatus();

    cout << "3 . Selecting item with insufficient funds :" << endl;
    machine.selectItem();
    machine.printStatus();

    cout << "4. Adding more coins" << endl;
    machine.insertCoin(10);
    machine.printStatus();

    cout << "5. Dispensing item : " << endl;
    machine.dispense();
    machine.printStatus();

    cout << "7. Buying last item : " << endl;
    machine.insertCoin(20);
    machine.selectItem();
    machine.dispense();
    machine.printStatus();

    cout << "8. Trying to use sold out machine : " << endl;
    machine.insertCoin(5);

    cout << "9. Trying to use sold out machine : " << endl;
    machine.refill(2);
    machine.printStatus();

    return 0;
}