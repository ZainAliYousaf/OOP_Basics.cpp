#include<iostream>
using namespace std;

int* sum(int a,int b){
	int* result=new int;
	*result=a+b;
	return result;
}
void fun(int* a){
	*a+=10;
}

class student{
	public:
	string name;
};

class Animal{
	public:
		virtual void makesound(){
		cout<<"anysound";
		}
};

class Dog:public Animal{
	public:
	void makesound(){
		cout<<"woowoo"<<endl;
	}
};

class Cat:public Animal{
	public:
	void makesound(){
		cout<<"meoow"<<endl;
	}
	
};

int main(){
	Animal* animal1=new Dog();
	Animal* animal2=new Cat();
	animal1->makesound();
	animal2->makesound();
	
	delete animal1;
	delete animal2;
	
	
	student zain;
	student* ptr=&zain;
	ptr->name="zaun";
	
	int a=10;
	int* Ptr=&a;
	cout<<*Ptr<<endl;
	*Ptr=20;
	cout<<a;
    int arr[5]={1,2,45,17,5};
    int* p=&arr[0];
    for(int i=0;i<5;i++){
    	cout<<*(p+i)<<endl;
	}
	
	int *dynamic=new int;
	*dynamic=45;
	cout<<*dynamic<<endl;
	delete dynamic;
	int x=29;
	int* ptr1=&x;
	int** ptr2=&ptr1;
	cout<<**ptr2;
	
    int* ptrarr[5];
    for(int i=0;i<5;i++){
    	ptrarr[i]=new int;
    	*ptrarr[i]=i+8;
   	    cout<<"value of ptrarr "<<i<<" = "<<*ptrarr[i]<<endl;
	}
	int* Result=sum(5,6);
	cout<<Result<<endl;
	int A=10;
	fun(&A);
	cout<<A;
}
