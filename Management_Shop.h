#ifndef SHOP
#define SHOP
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
using namespace std;


class Product {
    private :
               string  name         ;
        const  int     code         ;
               double  price        ;
               int     Quantity     ;
               bool    offer        ;
               double  offer_val    ;
               double  new_price    ;
        static int     no_products  ; // Number of total product types (Types not Quantity)
        static int     no_Sales     ; // Number of sold products
        static int     no_Purchases ; // Number of purchased products

    public :

        // Parametrized Constructors
        // Create a product with or without an offer
        Product(string n, int c , int P , int Q)                  ;
        Product(string n, int c , int P , int Q , double off_val) ;
        

        //////////////// Product Operations /////////////////////

        // Create a new product after validating its input
        static Product Creat_Product    ()         ;

        // Sell a specific quantity of the product
        void           Sell_Product     (int x)    ;

        // Edit the product name
        void           Edit_Name        ()         ;

        // Edit the product price
        void           Edit_Price       ()         ;

        // Check if an offer exists and add or modify it
        void           Offer_Exist      ()         ;

        // Edit the product quantity and update sales/purchases
        void           Edit_Quantity    ()         ;        
        


        //////////////// Helper Functions /////////////////////

        // Add or modify the product offer value
        void           Edit_Offer_Val   ()                ;

        // Calculate the new price after applying the discount
        double         Set_New_Price    (double Off_Val)  ; 
        
        // Display basic product information
        void           Display          ()   const        ;

        // Return the product code
        int            Get_Code         ()   const        ;
        
        /////////////// Getters & Validation Functions ///////////////

        // Return the current product quantity
        int            Get_Quantity       () const  ;

        // Display complete product information
        void           InfoProduct        () const  ;

        // Return the total number of sold products
        static int     Get_no_Sales       ()        ;

        // Return the total number of purchased products
        static int     Get_no_Purchases   ()        ;

        // Return the total number of product types
        static int     Get_no_products    ()        ;

        // Get and validate the product name
        static string   Check_name        ()        ;

        // Get and validate the product code
        static int      Check_code        ()        ;

        // Get and validate the product price
        static double   Check_Price       ()        ;

        // Get and validate the product quantity
        static int      Check_Quantity    ()        ;

        // Get and validate the offer percentage
        static double   Check_Offer_Val   ()        ;

        // Get a product code and make sure it is unique
        static int      Check_Unique_Code ()        ;

};

// Global vector containing all products in the shop
extern vector <Product> products;

// Add the quantity of a Product to a running total (Operator Overloading)
int      operator+        (int Sum , const Product& P1) ; 

// Search for a product using its code and return its address
Product* Search_product   ()                            ;

// Calculate the total quantity of all products in the shop
int      Total_Products   ()                            ; 

// Display information for all products
void     All_Products     ()                            ;

// Check whether a product code is unique
bool     Is_Code_Unique   (int c)                       ;

// Clear invalid input from cin
void     Clear_Input      ()                            ;


#endif