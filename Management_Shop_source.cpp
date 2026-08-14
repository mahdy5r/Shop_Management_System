    
#include "Management_Shop.h"
using namespace std;

/////////////////// There is No Offer ///////////////////
/////////////////////////////////////////////////////////
Product::Product(string n, int c , int P , int Q) 
    : name(n) , code(c) , price(P) , Quantity(Q) ,
     offer(0) , offer_val(0) , new_price(0) 
    {

    }
////////////////////////////////////////////////////////
////////////////////////////////////////////////////////



///////////////////// There is Offer ////////////////////
/////////////////////////////////////////////////////////
Product::Product(string n, int c , int P , int Q , double off_val) 
    : Product(n ,  c ,  P , Q)  
{
    offer = 1 ;
    offer_val = off_val;
    new_price = Set_New_Price(off_val);
}
////////////////////////////////////////////////////////
////////////////////////////////////////////////////////


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
Product Product::Creat_Product (){
        string n ; int c , Q ; double P , off_val;

        n = Check_name();
        c = Check_Unique_Code();
        P = Check_Price();
        Q = Check_Quantity();

        cout << "Is there an offer? (Y/N)\n";
        char ans;
        cin >> ans;
        if (ans == 'y' || ans == 'Y'){
            off_val = Check_Offer_Val();
            no_products++;
            return Product(n , c , P , Q , off_val);   
            }
            else {
               no_products++;  
                return Product(n , c , P , Q);
            }
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
void Product::Sell_Product (int x){
    if(x <= 0){
        cout << "\nInvalid quantity.\n";
    } 
    else if (Quantity >= x) {
        Quantity -= x;
        no_Sales += x ;
        cout << "\nProduct sold successfully. Thank you for shopping with us!\n"; 
    } else {
        cout << "\nNot enough stock available.\n";
    }
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
void Product::Edit_Name(){
    name = Check_name();
    cout << "Product name updated successfully.\n";
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
void Product::Edit_Price (){
    price = Check_Price();

    if (offer == 1){
        new_price = Set_New_Price(offer_val);
    }
    cout << "\nProduct price updated successfully.\n";
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
void Product::Edit_Quantity (){
    int temp = 0; char ans;
    int Q = Check_Quantity();
    if (Q > Quantity){
        temp = Q - Quantity;
        cout << "Have any purchases been made already? (Y/N)\n";
        cin >> ans;
        if (ans == 'Y' || ans == 'y'){
            no_Purchases += temp;
            cout << "Successfully added to purchase transactions.\n";
        }
    } 
    else if (Q < Quantity){
        temp = Quantity - Q ;
        cout << "Have any sales been made already? (Y/N)\n";
        cin >> ans;
        if (ans == 'Y' || ans == 'y'){
            no_Sales += temp;
            cout << "Successfully added to sales transactions.\n";
        }  
    }
    Quantity = Q;
    cout << "\nProduct quantity updated successfully.\n";
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
void Product::Edit_Offer_Val () {
    offer_val = Check_Offer_Val();
    offer = 1;
    new_price = Set_New_Price(offer_val); 
    cout << "\nOffer value updated successfully.\n";  
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
void Product::Offer_Exist(){
    char ans;
    if (offer == 0) {
        cout << "No offers are available for this product.\n";
        cout << "Do you want to add an offer to this product? (Y/N)\n";
        cin >> ans;
        if (ans == 'y' || ans == 'Y') {
            Edit_Offer_Val();

        }
        else {
            cout << "Thank you!\n";
        }

    }
    else if (offer == 1) {
        cout << "Current Offer Value = "  << offer_val << "\n";
        cout << "Do you want to change the offer value? (Y/N)\n";
        cin >> ans;
        if (ans == 'y' || ans == 'Y') {
            Edit_Offer_Val();
        }
        else {
            cout << "Thank you!\n";
        }
    }

}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
int Product::Get_Quantity () const {
    return Quantity;
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
int Product::Get_Code () const {
    return code;
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
void Product::Display () const {
    cout << "\n===================================\n\n";
    cout << "Product Name       : "  << name  << "\n";
    cout << "Product Code       : "  << code  << "\n";
    cout << "Available Quantity : ";
    if (Quantity == 0)  cout << "Out of Stock\n";
    else                cout << Quantity << "\n";
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
void Product::  InfoProduct () const {
    if (offer == 0){
        Display();
    cout << "Product Price      : " << price << "\n";
    }
    else if (offer == 1) {
    Display();
    cout << "Price Before Offer : " << price << "\n";
    cout << "Offer Value        : " << offer_val << " %\n";
    cout << "Price After Offer  : " << new_price << "\n";
    }
    cout << "\n===================================\n\n";

}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
double Product::Set_New_Price(double Off_Val){
    return price - (price * (Off_Val/100.0));
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
int Product::Get_no_Sales () {
    return no_Sales;
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
int Product::Get_no_Purchases () {
    return no_Purchases;
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
int Product::Get_no_products () {
    return no_products;
}



///////////////////////////////////////////////////////
//////////////////// Static members ///////////////////
int Product::no_products  = 0 ;
int Product::no_Sales     = 0 ;
int Product::no_Purchases = 0 ;
////////////////////////////////////////////////////////
////////////////////////////////////////////////////////


///////////////////////////////////////////////////////
///////////////////////////////////////////////////////
int operator+ (int Sum , const Product& P1){
    return Sum + P1.Get_Quantity();
}


///////////////////////////////////////////////////////
////////////////// Vector of Product //////////////////
vector <Product> products; 
///////////////////////////////////////////////////////
///////////////////////////////////////////////////////


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
Product* Search_product (){
    int c;
    c = Product::Check_code();
    for (auto& Pr : products){
        if (Pr.Get_Code() == c){
            return &Pr;
        }
    }
    cout << "This product does not exist.\n";
    return nullptr;
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
string Product::Check_name (){
    string n;

    cout << "Enter the product name : "; 
    cin.ignore(numeric_limits<streamsize>::max() , '\n');
    getline(cin >> ws , n);

    while (n.empty() || n.find_first_not_of(' ') == string::npos){
        cout << "Invalid Name. Please try again.";
        getline(cin >> ws , n);
    }

    return n;
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
int Product::Check_code (){
    int c;
    cout << "Enter the product code : "; 
    cin >> c;

    while(true){

        if(cin.fail()){

            Clear_Input();
            cout << "Invalid input. Please enter a number: ";
        }
        else if (c < 0) {
            cout << "Invalid code. Please try again.";
        }
        else{
            break;
        }
        cout << "Enter the product code : "; 
        cin >> c;
    }
    return c;
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
double Product::Check_Price (){
    double P;
    cout << "Enter the product price : "; 
    cin >> P;
    while(true){

        if(cin.fail()){

            Clear_Input();
             cout << "Invalid input. Please enter a number: ";

        }
        else if (P <= 0) {
            cout << "Invalid Price. Please try again.";
        }
        else {
            break;
        }
        cout << "Enter the product price : "; 
        cin >> P;
    }
    return P;
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
int Product::Check_Quantity (){
    int Q;
    cout << "Enter the product Quantity : "; 
    cin >> Q;

    while(true){

        if (cin.fail()){
            Clear_Input();
            cout << "Invalid input. Please enter a number: ";
        } 
        else if (Q < 0) {
            cout << "Invalid Quantity. Please try again.";
        }
        else {
            break;
        }
        cout << "Enter the product Quantity : "; 
        cin >> Q;
    }
    return Q;
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
double Product::Check_Offer_Val (){
    double off_val;
    cout << "Enter the offer value:";
    cin >> off_val;

    while(true) {
        if (cin.fail()){

            Clear_Input();
            cout << "Invalid input. Please enter a number: ";
        } 
        else if (off_val <= 0 || off_val > 100){
            cout << "Invalid offer value. Please try again.";
        }
        else {
            break;
        }
        cout << "Enter the offer value:";
        cin >> off_val;
    }
    return off_val;
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
int Total_Products (){
    int sum = 0;
    for (const auto& P : products){
        sum = sum + P ;
    }
    return sum;
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
void All_Products (){
    cout << "\n===== ALL PRODUCTS IN THE SHOP =====\n\n";
    for (const auto& P : products){
        P.InfoProduct();
    }
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
int Product::Check_Unique_Code(){
    int c;
    cout << "Enter the product code : "; 
    cin >> c;

    while (true)
    {
        if (cin.fail()){
            Clear_Input();
            cout << "Invalid input. Please enter a number: ";
        }
        else if (c < 0){
            cout << "Invalid code. Please try again.";
        }
        else if (!Is_Code_Unique(c))  {
            cout << "This code already exists. Please enter another code.\n";
        }
        else {
            break;
        }
        cout << "Enter the product code : "; 
        cin >> c;
    }

    return c;
    
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
 bool Is_Code_Unique (int c){
    for (const auto& P : products){
            if (P.Get_Code() == c) {
                return false;
           }     
    }
    return true;
}


////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
void Clear_Input(){
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max() , '\n');
}
