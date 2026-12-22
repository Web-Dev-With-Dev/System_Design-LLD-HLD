#include <iostream>
using namespace std;

class WalkableRobot {
    public:
        virtual void walk() = 0;
        virtual ~WalkableRobot() {}
};

class NormalWalk : public WalkableRobot {
    public :
        void walk() override {
            cout << "Walking normally...."<<endl;
        }
};

class NoWalk : public WalkableRobot {
    public :
        void walk() override {
            cout << "cannot walk..."<<endl;
        }
};

class TalkableRobot {
    public :
        virtual void talk() = 0;
        virtual ~TalkableRobot() {}
};

class NormalTalk : public TalkableRobot {
    public :
        void talk() override {
            cout<<"Talking normally..."<<endl;
        }
};

class NoTalk : public TalkableRobot {
    public:
        void talk() override {
            cout << "cannot talk..."<<endl;
        }
};

class FlyableRobot {
    public:
        virtual void fly() = 0;
        virtual ~FlyableRobot() {} 
};

class NormalFly : public FlyableRobot {
    public :
        void fly() override {
            cout << "Normaly fly..."<<endl;
        }
};

class NoFly : public FlyableRobot {
    public:
        void fly() override {
            cout<< "cannot fly..."<<endl;
        }
};

class Robot {
    protected:
        WalkableRobot* walkBehavior;
        FlyableRobot* flyBehavior;
        TalkableRobot* talkBehavior;
    
    public:
        Robot(WalkableRobot* w , FlyableRobot* f, TalkableRobot* t){
            this->walkBehavior = w;
            this->flyBehavior = f;
            this->talkBehavior = t;
        }

        void walk(){
            walkBehavior->walk();
        }

        void fly(){
            flyBehavior->fly();
        }

        void talk(){
            talkBehavior->talk();
        }

        virtual void projection() = 0;
};

class CompanionRobot : public Robot {
    CompanionRobot(WalkableRobot* w , FlyableRobot* f , TalkableRobot* t) : Robot(w,f,t) {}

    void projection() override {
        cout<<"Display friedly companion features..."<<endl;
    }
};

class WorkerRobot : public Robot {
    WorkerRobot(WalkableRobot* w , FlyableRobot* f , TalkableRobot* t) : Robot(w,f,t) {}

    void projection() override {
        cout << "Displaying worker efficiency stats..."<<endl;
    }
};

