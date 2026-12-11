#include<iostream>
using namespace std;

class bike{
int speed,angle,status;

public:
void startbike(){
	cout<<"Engine is on"<<endl;
	status=1;
}

void turnoff(){
	cout<<"Engine is off"<<endl;
	status=0;
}

void increasespeed(){
	cout<<"Speed is increased by 5km/h"<<endl;
	speed=speed+5;
	if(speed>120){
		speed=120;
	}
}

void decreasepeed(){
	cout<<"Speed is decreased by 10km/h"<<endl;
	speed=speed-10;
	if(speed<0){
		speed=0;
	} 
}

void right(){
	cout<<"Moving 10 degree to the right"<<endl;
	angle=angle+10;
	if(angle>360){
		angle=360;
	}
	cout<<angle;
}

void left(){
	cout<<"Moving 10 degree to the left"<<endl;
	angle=angle-10;
	if(angle<0){
		angle=360-angle;
	}
	cout<<angle;
}

void rider(){
	startbike();
	int choice;
	do{
		cout<<"press 1 for moving forward"<<endl;
		cout<<"press 2 for moving to right"<<endl;
		cout<<"press 3 for moving to left"<<endl;
		
		cin>>choice;
		switch(choice){
			case 1:
				increasespeed();
				break;
			
			case 2:
			    right();
				break;
				
			case 3:
			    left();
				break;
				
						
		}
	}while(choice!=0);
}
};


int main(){
	bike mybike;
	mybike.rider();
	mybike.turnoff();
}


