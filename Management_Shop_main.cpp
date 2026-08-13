#include "Management_Shop.h"

int main (){
    cout << fixed << setprecision(2);
    while (true){
        short choice;
        cout << R"( 
╔════════════════════════════════════════════════════╗
║                  🛒 PRODUCT SHOP                   ║
╠════════════════════════════════════════════════════╣
║                                                    ║
║  PRODUCT MANAGEMENT                                ║
║  ────────────────────────────────────────────────  ║
║   1. Add New Product                               ║
║   2. Sell Product                                  ║
║   3. Edit Product Name                             ║
║   4. Edit Product Price                            ║
║   5. Edit Offer Value                              ║
║   6. Edit Product Quantity                         ║
║                                                    ║
║  PRODUCT INFORMATION                               ║
║  ────────────────────────────────────────────────  ║
║   7. View Available Quantity                       ║
║   8. View All Products                             ║
║   9. Search and View Product                       ║
║                                                    ║
║  SHOP STATISTICS                                   ║
║  ────────────────────────────────────────────────  ║
║   10.  View Number of Sales                        ║
║   11. View Number of Purchases                     ║
║   12. View Number of Product Types                 ║
║   13. View Total Products in Shop                  ║
║                                                    ║
║   0. Exit                                          ║
╚════════════════════════════════════════════════════╝

Enter your choice: )" << "\n";

cin >> choice;

while(cin.fail()){
    Clear_Input();
    cout << "Invalid input. Please enter a number: ";
    cin >> choice;
}

switch (choice) {
    case 0 : {
        cout << R"(
========================================
Thank you for using Electronic Shop!
        Have a great day!
========================================)" << "\n";
        
            return 0;
    }

    case 1 : {
        products.push_back(Product::Creat_Product());
        cout << "\nProduct added successfully.\n";
        break;
    }

    case 2 : {
        int n;
        cout << "Enter the number of products : ";
        cin >> n;

        while(cin.fail()){
        Clear_Input();
        cout << "Invalid input. Please enter a number: ";
        cin >> n;
        }

        Product *P = Search_product();

        if (P != nullptr){
            P -> Sell_Product(n);
        }

        break;
    }

    case 3 : {
        Product *P = Search_product();

        if (P != nullptr){
            P -> Edit_Name();
        }

        break;
    }

    case 4 : {
        Product *P = Search_product();

        if (P != nullptr){
            P -> Edit_Price();
        }

        break;
    }

    case 5 : {
        Product *P = Search_product();

        if (P != nullptr){
            P -> Offer_Exist();
        }

        break;
    }

    case 6 : {
        Product *P = Search_product();

        if (P != nullptr){
            P -> Edit_Quantity();
        }

        break;
    }


    case 7 : {
        Product *P = Search_product();

        if (P != nullptr){
                if (P -> Get_Quantity() == 0) {
                    cout << "Out of Stock\n";
                }
                else {
                    cout << "Available Quantity: " << P -> Get_Quantity() << "\n";
                }
        }

        break;
    }

    case 8 : {
        All_Products();
        break;
    }

    case 9 : {
        Product *P = Search_product();

        if (P != nullptr){
            P -> InfoProduct();
        }

        break;
    }

    case 10 : {
        cout << "\nTotal Sales Operations: " << Product::Get_no_Sales() << "\n";
        break;
    }

    case 11 : {
        cout << "\nTotal Purchase Operations: " << Product::Get_no_Purchases() << "\n";
        break;
    }

    case 12 : {
        cout << "\nTotal Product Types: " << Product::Get_no_products() << "\n";
        break;
    }

    case 13 : {
        cout << "\nTotal Products in Shop: " << Total_Products() << "\n";
        break;
    }

    default : {
        cout << "\nInvalid choice. Please try again.\n";
        break;
    }
    
}
}
}