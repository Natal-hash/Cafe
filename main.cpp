#include<iostream>
#include<vector>
#include<memory>

//здесь создала общий класс напитков "Drink"
class Drink{

    private:
    std::string name_; //название напитка
    double price_=0;   //цена напитка
    
    public:
    //это конструктор который принимает название напитка и цену
    Drink(const std::string& name, double price):name_(name), price_(price){}

    //виртуальный метод, который сообщает клиенту о том, что его напиток готовится
    void virtual preparate()=0;

    //это метод, который выводит сообщение о стоимости напитка
    double getPrice(){
        return price_;
    }
};

//здесь класс "Coffee", который наследуется от Drink
class Coffee : public Drink{
        public:
    Coffee() : Drink ("Coffee", 100){} //здесь я инициализирую объект Coffee

    void preparate()override { 
        std::cout<<"Preparating coffee"<<std::endl; //зто метод, реализующий виртуальный метод, выводит сообщение "Кофе котовится в данный момент"
    }
};

//здесь класс "Tea" наследуется от Drink, вообщем аноглогично как в "Coffee"
class Tea : public Drink {
    public:
    Tea() : Drink("Tea", 50){}

    void preparate()override {
        std::cout<<"Preparating tea"<<std::endl;
    }
};

//это общий класс еды "Food", от него наследуются класс "Burger" и класс "Calad" (анологично как в Drink, Coffee, Tea)
class Food{
private:
std::string name_;
double price_=0;

public:
Food(const std::string& name, double price) : name_(name), price_(price){}

void virtual preparate()=0;
double getPrice(){
return price_;
}

};

class Burger : public Food{
public:
Burger() : Food("Burger", 300){}

void preparate() override{
    std::cout<<"Preparating burger"<<std::endl;
}

};

class Calad : public Food{
public:
Calad() : Food("Calad", 200){}

void preparate() override{
    std::cout<<"Preparating calad"<<std::endl;
}

};

//здесь класс "PayStrategy", он нужен, чтобы клиент мог выбирать оплату картой или наличкой.
//сделовательно от этого класса наследуются другие классы: класс CardPay и класс Cash
class PayStrategy{
public:

virtual void pay(double payStrategy)=0;
virtual ~PayStrategy() {} 

};

class CardPay : public PayStrategy{
public:
void pay(double pay) override {
std::cout<<"Paid "<<pay<<" by card"<<std::endl; //просто выводит сообщение, что заказ оплачен на такую-то сумму картой
}

};

class Cash : public PayStrategy{
public:
void pay(double pay) override{
   std::cout<<"Paid "<<pay<<" by card"<<std::endl; //просто выводит сообщение, что заказ оплачен на такую-то сумму наличкой
}
};

//это класс Order, в котором содержится вся информация о заказе: что заказано и на какую сумму
class Order{
public:
std::vector<std::unique_ptr<Drink>> drink; //в векторе содержится заказ (напитки) клиента (в векторе хранятся умные указатели)
std::vector<std::unique_ptr<Food>> food;   //в векторе содержится заказ(еда) клиента (в векторе хранятся умные указатели)
std::unique_ptr<PayStrategy> payStrateg;   //это умный указатель, который будет указывать на объект оплаты картой или наличкой

void addDrink(std::unique_ptr<Drink> d) { 
    drink.push_back(std::move(d));
} 

void addFood(std::unique_ptr<Food> f){
    food.push_back(std::move(f));
}


void payStrategg(std::unique_ptr<PayStrategy> p){
    payStrateg=std::move(p);
}

void orderPrepare() { //это метод который выводит сообщение что напиток готовится 
 for(const auto& d : drink) {
    d->preparate();
 }

 for(const auto& f : food) {//это метод который выводит сообщение что еда готовится 
    f->preparate();
 }
}

void payed() {  //это метод который считает общую сумму заказа
    double sum=0;
   for(const auto& d : drink) {
    sum+=d->getPrice();
   }

   for(const auto& f : food) {
    sum+=f->getPrice();
   }

   payStrateg->pay(sum);
}
};

//класс который содежит всю информацию о клиенте, его имя, что заказал и на какую сумму
class Customer { 
    private:
    std::string name_;
public:
Customer(const std::string& name) : name_(name){}

void customerOrder(Order& o){
 o.orderPrepare();
 o.payed();

}

};



int main() {
  Customer c("Ola");

  Order order;

  order.addDrink(std::make_unique<Coffee>());
  order.addFood(std::make_unique<Burger>());
  order.payStrategg(std::make_unique<CardPay>());

  c.customerOrder(order);



    return 0;
}











































// class Drink{

// private:
// std::string name_;
// double price_=0;

// public:
// Drink(const std::string& name, double price):name_(name), price_(price){}
// virtual ~Drink() {}

// void virtual prepare() =0;
// double getPrice() {
// return price_;
// }
// };

// class Coffee : public Drink{
//     public:
 
//     Coffee() : Drink("Coffee", 100){}
    
//     void prepare() override{
//         std::cout<<"Coffee preparing"<<std::endl;
//     }
// };

// class Tea : public Drink{

//     public:
//     Tea(): Drink("Tea", 70){} 

//     void prepare() override{
//     std::cout<<"Tea preparing"<<std::endl;
//     }
// };

// class Food{
//     private:
//     std::string name_;
//     double price_=0;

//     public:
//     Food(const std::string& name, double price) : name_(name), price_(price){} 
//     void virtual prepare()=0;

//     double getPrice() {
//         return price_;
//     }

// };

// class Burger : public Food{
//     public:
//     Burger() :  Food("Burger", 200){}

//     void prepare() override{
//     std::cout<<"Burger preparing"<<std::endl;

//     }
// };

// class Calad : public Food{

//     public:
//     Calad() : Food("Calad", 300){}

//     void prepare() override{
//     std::cout<<"Burger preparing"<<std::endl;
//     }
// };

// class PayStrategy{

//     public:    
//     void virtual pay(double amount)=0;
//     virtual ~PayStrategy() {}

// };

// class CardPayment : public PayStrategy{

//     public:
//     void pay(double amount) override{
//     std::cout<<"Paid "<<amount<<" by card. "<<std::endl;  
//     }
// };

// class CashPayment: public PayStrategy{

// void pay(double amount) override {
//   std::cout<<"Paid "<<amount<<" in cash. "<<std::endl;   
// }

// };

// class Order{
//     private:
//     std::vector<Drink*> drinks; 
//     std::vector<Food*> foods;
//     PayStrategy* payment;

//     public:
//     void addDrink(Drink* drink){ 
//         drinks.push_back(drink); 
//     }

//     void addFood(Food* food) {

//     foods.push_back(food);

//     }

//     void setPayment(PayStrategy* p) { 
//         payment=p;
//     }

//     void prepareOrder() {

//         for(auto d : drinks) {
//             d->prepare();
//         }

//         for(auto f : foods) {
//             f->prepare();
//         }
//     }

//     void payOrder() {
//         double total=0;
//         for(auto d : drinks) {

//             total+=d->getPrice();
//         }

//         for(auto f : foods) {
//             total+=f->getPrice();
//         }

//         payment->pay(total);
//     }

// };

// class Customer{

// private:
// std::string name_;

// public:
// Customer(const std::string& name) : name_(name){}
// void plaseOrder(Order& order){
// std::cout<<"Name: "<<name_<<std::endl;  
// order.prepareOrder();
// order.payOrder(); 
// }

// };

// int main() {
// setlocale(LC_ALL, "ru");

// Customer c("Alice");
// Order order;
// order.addDrink(new Coffee());
// order.addFood(new Burger());
// order.setPayment(new CardPayment());

// c.plaseOrder(order);

// return 0;

// }

