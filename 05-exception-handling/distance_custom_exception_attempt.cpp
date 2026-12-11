#include<iostream>
using namespace std;

class Distance{
	int feet;
	float inches;
	public:
		void setdistance(int feet,float inches){
			this->feet=feet;
			this->inches=inches;
			if(inches>=12){
				throw invalidinchesvaluesException;
			}
		}
		Distance(){
			cout<<"constructor is called "<<endl;
		}
		~Distance(){
			cout<<"destructor is called "<<endl;
		}
		void showdistance(){
			cout<<"feet= "<<feet<<endl;
			cout<<"inches= "<<inches<<endl;
		}
};
class invalidinchesvaluesexception:public std:Distance{
};

int main(){
	Distance d1;
	try{
	d1.setdistance(5,7.9);
}catch(int ecode){
	if(invalidinchesvaluesexception)
	{
	cout<<"please enter inches values again"<<endl;
    }
}
	d1.showdistance();
}
