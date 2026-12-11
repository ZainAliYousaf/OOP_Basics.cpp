#include<iostream>
using namespace std;

class employee{
	public:
	string name;
	int salary;
	int id;
	int a,b,c;
	void setData(int a,int b,int c);
	void getData(){
	cout<<"The value of a is "<<a<<endl;
	cout<<"The value of b is "<<b<<endl;
	cout<<"The value of c is "<<c<<endl;
    }
};

void employee :: setData(int a,int b,int c){
	a=5;
	b=6;
	c=7;
}


int main(){
	employee zain;
//	for(int i=1;i<4;i++){
//	cout<<"Enter "<<i<<" employee name :"<<endl;
//	cin>>zain.name;
//	cout<<"Enter employee salary :"<<endl;
//	cin>>zain.salary;
//	cout<<"Enter employee ID :"<<endl;
//	cin>>zain.id;
//    } 
    zain.setData(1,2,3);
    zain.getData();
}
