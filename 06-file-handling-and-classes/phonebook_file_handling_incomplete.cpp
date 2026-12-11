#include<iostream>
#include<fstream>
using namespace std;

class invalid_record_format_exception{
	
};
class contact{
	public:
		string contact_name;
		string phone;
		string email;
		
		contact(){
			
		}
		contact(string name,string ph,string mail){
			contact_name=name;
			phone=ph;
			email=mail;
		}
		void display_contact(){
			cout<<contact_name<<"\t  | "<<phone<<"\t | "<<email<<endl;
		}
};

class phone_book{
	private:
		static const int Max=10;
		int phone_book_size=0;
		contact contacts[Max];
		public:
			void load_phone_book(string file_path){
				ifstream load;
				load.open("file_path");
				string line;
				int cnt=0;
				
				while(!load.eof()){
					getline(load,line);
					contacts[cnt++]=build_contact(line);
				}
			}
			contact build_contac(string str){
				contact cnt;
				int pos=str.find(",");
				if(pos==-1){
					throw invalid_record_format_exception
				}
				cnt.phone=str.substr(0,pos);
				str.erase(0,pos+1);
				cnt.email=str;
				phone_book_size++;
				return cnt;
			}
			void display_contacts(){
			    for(int i=0;i<phone_book_size-1;i++){
                contacts[i].display_contact();
        }
    }
};

int main(){
	cout<<"in main.....";
	phone_book mybook;
	cout<<"loading phone book"<<endl;
	mybook.load_phone_book("test.csv");
	mybook.display_contacts();
}

