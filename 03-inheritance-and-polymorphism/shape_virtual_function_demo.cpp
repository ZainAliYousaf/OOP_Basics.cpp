#include<iostream>
using namespace std;

class Shape{
	public:
		virtual void draw(){
		}
};
class Circle:public Shape{
	public:
		void draw(){
			cout<<"()"<<endl;
		}
};
class Square:public Shape{
	public:
		void draw(){
			cout<<"[]"<<endl;
		}
};
int main(){
	Shape* shape[4];
	shape[0]=new Circle();
	shape[1]=new Square();
	for(int i=0;i<4;i++){
		shape[i]->draw();
	}
}

