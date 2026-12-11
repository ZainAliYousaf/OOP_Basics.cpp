#include<iostream>
#include<fstream>
#include<exception>
#include<windows.h>
using namespace std;

const int Maxlength=50;

void title(){
	char Title[29]={'W','A','R','E','H','O','U','S','E',' ','M','A','N','A','G','E','M','E','N','T',' ','S','Y','S','T','E','M'};
	cout<<endl<<endl<<endl;
	for(int i=1;i<48;i++){
		cout<<"-";
		Sleep(50);
	}
	cout<<">";
	for(int i=0;i<28;i++){
		cout<<Title[i];
		Sleep(200);
	}
	cout<<"<";
	for(int i=1;i<40;i++){
		cout<<"-";
		Sleep(50);
	}
	cout<<endl<<endl<<endl<<endl;
	cout<<"\t\t\t\t\t\t\t\t\t\tMADE BY : ZAIN ALI YOUSAF"<<endl;
	Sleep(2000);
	system("CLS");
}

class Product{
	protected:
	int Id;
	string productName;
	int quantity;
	float price;
	public:
	    Product(int Id,const string& productName,int quantity,float price){
			this->Id=Id;
			this->productName=productName;
			this->quantity=quantity;
			this->price=price;	
		}
		int getid()const {return Id;}
		string getname()const {return productName;}
		int getquantity()const {return quantity;}
		float getprice()const {return price;}
		
		void updateQuantity(int qty) {
        if (qty < 0) {
            throw "Quantity cannot be negative";
        }
        quantity = qty;
    }
    
        void updateprice(float price) {
        if (price < 0) {
            throw "Price should not be in negative";
        }
        this->price = price;
    }
    
		
		void display()const {

            cout<<"Id : "<<Id<<",  Name:  "<<productName<<",  Quantity:  "<<quantity<<",  Price:   "<<price<<endl;		
		}	
};

class Warehouse{
	Product* inventory[Maxlength];
	int itemcount;
	public :
		Warehouse():itemcount(0) {}
		~Warehouse(){
			for(int i=0;i<itemcount;i++){
				delete inventory[i];
			}
		}
		
		void addproduct(Product* product ){
			if(itemcount>=Maxlength){
				throw "Warehouse is full";
			}
			inventory[itemcount++]=product;
		}
		
		void updateQuantity(int id, int quantity) {
        for (int i = 0; i < itemcount; i++) {
            if (inventory[i]->getid() == id) {
                int newQuantity = inventory[i]->getquantity()-quantity;
                if (newQuantity < 0) {
                    throw "Not enough stock available";
                }
                inventory[i]->updateQuantity(newQuantity);
                return;
            }
        }
        throw "Item not found";
    }
		
		void updatestock(int id,int quantity,float price){
			for(int i=0;i<itemcount;i++){
				if(inventory[i]->getid()==id){
					cout<<"After Update :"<<endl;
					inventory[i]->updateQuantity(quantity);
					inventory[i]->updateprice(price);
					return;
				}
			}
			throw "Item not found";
		}
		
		void displayinventory()const {
			cout<<"Available Stock :"<<endl;
		    for(int i=0;i<itemcount;i++){
		    	inventory[i]->display();
			}
		}
		
		void saveinventory(const string& filename){
			ofstream file("warehouse");
			if(!file.is_open()){
				throw "Could not open file";
			}
			for(int i=0;i<itemcount;i++){
				file<<inventory[i]->getid()<<" , "<<inventory[i]->getname()<<" , "<<inventory[i]->getquantity()<<" , "<<inventory[i]->getprice()<<endl;
			}
			file.close();
		}
		
		void loadinventoy(const string& filename){
			ifstream file("warehouse");
			if(!file.is_open()){
				throw "could not open file";
			}
			int itemcount=0;
			int id,quantity;
			float price;
			string Name;
			while(file>>id){
				file.ignore();
				getline(file,Name,',');
				file>>quantity;
				file>>price;
			}
			file.close();
		}
};


class Order{
	int orderid;
	int productids[Maxlength];
	int quantities[Maxlength];
	float prices[Maxlength];
	int itemcount;
	public:
		Order(int orderid){
			this->orderid=orderid;
			itemcount=0;
		}
		
		void addorder(int productid,int quantity,float price){
			if (quantity<= 0){
            throw "Quantity must be positive";
        }
            if (itemcount>=Maxlength) {
            throw "Order is full";
        }
        productids[itemcount] = productid;
        quantities[itemcount] = quantity;
        prices[itemcount]=price;
        itemcount++;
        }

        void processOrder(Warehouse& warehouse){
            for (int i = 0;i<itemcount;i++){
                int productid = productids[i];
                int quantity = quantities[i];
                float price=prices[i];
                warehouse.updateQuantity(productid,quantity);
            }
       }
       
       void displayorder()const {
       	    cout<<"Your order info :"<<endl;
            for(int i=0;i<itemcount;i++){
            	cout<<"productId: "<<productids[i]<<" Quantity: "<<quantities[i]<<" price: "<<prices[i]<<endl;
			}
        }		
};


int main(){
		//title();
		try{
		    Warehouse warehouse;
		    warehouse.addproduct(new Product(1,"computers",25,10000.0));
		    warehouse.addproduct(new Product(2,"keys",20,10.0));
		    warehouse.addproduct(new Product(3,"gloves",30,100.0));
		
		    warehouse.displayinventory();
		    cout<<endl;
		    warehouse.updatestock(4,39,5000.0);
		    warehouse.displayinventory();
		    cout<<endl;
		    warehouse.saveinventory("warehouse.txt");
		    warehouse.loadinventoy("warehouse.txt");
		
            cout<<endl;
            Order order(1);
            order.addorder(1, 20,800.0);
            order.addorder(2, 10,500.0);
            
            order.displayorder();
            cout<<endl;
            order.processOrder(warehouse);
            warehouse.displayinventory();
		
		
	}catch(const char* msg){
		cerr<<"Error: "<<msg<<endl;
	}
	return 0;
}
