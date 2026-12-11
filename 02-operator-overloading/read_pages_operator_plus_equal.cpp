#include<iostream>
using namespace std;

class Read{
	int days,pages;
	public:
		Read(){
			pages=days=0;
		}
		void set(){
			cout<<"Enter how many pages you have read "<<endl;
			cin>>pages;
			cout<<"Enter how many days you have read "<<endl;
			cin>>days;
		}
		void show(){
			cout<<"You have read "<<pages<<" pages in "<<days<<" days"<<endl;
		}
		void operator +=(Read r){
			days=days+r.days;
			pages=pages+r.pages;
		}
};
int main(){
	Read r1,r2;
	r1.set();
	r2.set();
	r1+=r2;
	r1.show();
}
