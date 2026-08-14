#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

class Store
{
private:
     string user_name;
     string password;

     int prod_ID[20];
     string prod_Name[20];
     int prod_price[20];
     int prod_Qty[20];
     int purchase_ID;

     int total;

public:
     Store();

     void login();
     void menu();

     void addProd();
     void removeProd();
     void updateProd();
     void displayProd();
     void searchProd();
     void buyProd();
     void generateBill(int billNo, int pID, string pName, int price, int qty, int totalBill, int day, int month, int year);
     void showprod();
     void displaybill();
     void generatereport();

     void saveFile();
     void loadFile();
};

void clrscr()
{
     system("cls");
}

Store::Store()
{
     user_name = "admin";
     password = "1234";
     total = 0;
     purchase_ID = 1000;
     loadFile();
     fstream file;
     file.open("bill.txt", ios::in);

     int billNo, id, price, qty, totalBill;
     string date, name;

     while (file >> billNo >> date >> id >> name >> price >> qty >> totalBill)
     {
          purchase_ID = billNo;
     }

     file.close();
}

int main()
{
     Store s;
     s.login();
     return 0;
}

void Store::login()
{
     string input_username, input_password;
     clrscr();
     do
     {
          cout << "=============================================\n";
          cout << "       COMPUTER ACCESSORIES STORE\n";
          cout << "             LOGIN\n";
          cout << "=============================================\n";
          cout << "Enter Username: ";
          cin >> input_username;
          cout << "Enter Password: ";
          cin >> input_password;

          if (input_username == user_name && input_password == password)
          {
               cout << "Login Successful!\n";
               clrscr();
               menu();
               return;
          }
          else
          {
               cout << "Invalid Username and Password\n";
               system("pause");
               clrscr();
          }
     } while (true);
}

void Store::menu()
{
     int choice;
     cout << "==============================================================================" << endl;
     cout << "              WELCOME TO COMPUTER ACCESSORIES STORE MANAGMENET SYSTEM       " << endl;
     cout << "==============================================================================" << endl;
     cout << "1. Add Product\n";
     cout << "2. Remove Product\n";
     cout << "3. Update Product\n";
     cout << "4. Display Product\n";
     cout << "5. Search Product\n";
     cout << "6. Buy Product\n";
     cout << "7. Display Bill\n";
     cout << "8. Generate Sales Report\n";
     cout << "9. Exit\n";

     cout << "Enter your choice: ";

     cin >> choice;
     switch (choice)
     {
     case 1:
          cout << "";
          clrscr();
          addProd();

          break;
     case 2:
          cout << "";
          clrscr();
          removeProd();
          break;
     case 3:
          cout << "";
          clrscr();
          updateProd();
          break;
     case 4:
          cout << "";
          clrscr();
          displayProd();
          break;
     case 5:
          // cout << "case 5 running";
          clrscr();
          searchProd();
          break;
     case 6:
          cout << "";
          clrscr();
          buyProd();
          break;
     case 7:
          cout << "";
          clrscr();
          displaybill();
          break;
     case 8:
          cout << "";
          clrscr();

          generatereport();
     case 9:
          cout << "Exiting the program. Goodbye!\n";
          exit(0);
     default:
          cout << "Invalid choice. Please try again.\n";
          clrscr();
          menu();
     }
}
void Store::saveFile()
{
     fstream file;

     file.open("products.txt", ios::out); // Overwrite file with all current products

     if (!file)
     {
          cout << "Error: Cannot open file!" << endl;
          return;
     }

     for (int i = 0; i < total; i++)
     {
          file << prod_ID[i] << " "
               << prod_Name[i] << " "
               << prod_price[i] << " "
               << prod_Qty[i] << endl;
     }

     file.close();
     cout << "File saved successfully!" << endl;
}
void Store::addProd()
{
     bool found = false;

     // Check if array is full
     if (total >= 20)
     {
          cout << "\nError: Storage full! Cannot add more products!\n";
          system("pause");
          return;
     }

     cout << "\n=================================\n";
     cout << "         ADD PRODUCT\n";
     cout << "=================================\n";

     while (true)
     {
          cout << "Enter Product ID: ";
          cin >> prod_ID[total];

          found = false;

          for (int i = 0; i < total; i++)
          {
               if (prod_ID[i] == prod_ID[total])
               {
                    found = true;
                    break;
               }
          }

          if (found)
          {
               cout << "\nProduct ID Already Exists!\n";
               cout << "Please Enter Another Product ID.\n\n";
          }
          else
          {
               break;
          }
     }

     cout << "Enter Product Name: ";
     cin >> prod_Name[total];

     cout << "Enter Product Price: ";
     cin >> prod_price[total];

     cout << "Enter Product Quantity: ";
     cin >> prod_Qty[total];

     total++;

     saveFile();

     cout << "\nProduct Added Successfully!\n";

     system("pause");
     clrscr();
     menu();
}
void Store::loadFile()
{
     fstream file;

     file.open("products.txt", ios::in);

     if (!file)
     {
          cout << "No existing products file found. Starting fresh!" << endl;
          return;
     }

     total = 0;

     while (file >> prod_ID[total] >> prod_Name[total] >> prod_price[total] >> prod_Qty[total])
     {
          total++;
     }

     file.close();
     //     cout << "Loaded " << total << " products from file!" << endl;
}
void Store::displayProd()
{
     clrscr();
     string ch;

     fstream file;

     file.open("products.txt", ios::in);

     if (!file)
     {
          cout << "File Not Found!\n";
          system("pause");
          return;
     }

     int id, price, qty;
     string name;

     cout << "=============================================================\n";
     cout << "                  PRODUCT LIST\n";
     cout << "=============================================================\n";

     cout << "ID\tName\t\tPrice\tQuantity\n";
     cout << "-------------------------------------------------------------\n";

     while (file >> id >> name >> price >> qty)
     {
          cout << id << "\t"
               << name << "\t\t"
               << price << "\t"
               << qty << endl;
     }

     file.close();

     //     system("pause");
     cout << "Want to add more products? (y/n): ";
     cin >> ch;
     if (ch == "y" || ch == "Y")
     {
          clrscr();
          addProd();
     }
     else
     {
          clrscr();
          menu();
     }
}
void Store::searchProd()
{
     int searchID;
     bool found = false;

     cout << "=============================================\n";
     cout << "       Enter Product ID to search: \n";
     cout << "=============================================\n";

     cout << "Enter Product ID: ";
     cin >> searchID;

     for (int i = 0; i < total; i++)
     {
          if (prod_ID[i] == searchID)
          {
               cout << "Product Found!\n";
               cout << "ID: " << prod_ID[i] << endl;
               cout << "Name: " << prod_Name[i] << endl;
               cout << "Price: " << prod_price[i] << endl;
               cout << "Quantity: " << prod_Qty[i] << endl;
               found = true;
               break;
          }
     }
     if (!found)
     {
          cout << "Product not found!\n";
     }

     cout << "Press any key to return to the menu...\n";
     system("pause");
     clrscr();
     menu();
}

void Store::removeProd()
{
     int removeID;
     string ch;
     bool found = false;

     cout << "=============================================\n";
     cout << "       Enter Product ID to remove: \n";
     cout << "=============================================\n";

     cout << "Enter Product ID: ";
     cin >> removeID;

     for (int i = 0; i < total; i++)
     {
          if (prod_ID[i] == removeID)
          {
               // Shift all products after to left
               for (int j = i; j < total - 1; j++)
               {
                    prod_ID[j] = prod_ID[j + 1];
                    prod_Name[j] = prod_Name[j + 1];
                    prod_price[j] = prod_price[j + 1];
                    prod_Qty[j] = prod_Qty[j + 1];
               }
               total--;
               found = true;
               saveFile(); // Save changes to file
               cout << "Product removed successfully!\n";
               break;
          }
     }

     if (!found)
     {
          cout << "Product not found!\n";
     }
     cout << "Want to remove another product? (y/n): ";
     cin >> ch;
     if (ch == "y" || ch == "Y")
     {
          clrscr();
          removeProd();
     }
     else if (ch == "n" || ch == "N")
     {
          cout << "want to display products? (y/n): ";
          cin >> ch;
          if (ch == "y" || ch == "Y")
          {
               clrscr();
               displayProd();
          }
          else
          {
               clrscr();
               menu();
          }
     }
}
void Store::showprod()
{
     cout << "---------------------------------------------\n";
     cout << "               Product List: \n";
     cout << "---------------------------------------------\n";
     cout << " ID\tName\tPrice\tQuantity\n";
     for (int i = 0; i < total; i++)
     {
          cout << prod_ID[i] << "\t" << prod_Name[i] << "\t" << prod_price[i] << "\t" << prod_Qty[i] << endl;
     }
}
//
void Store::buyProd()
{
     int searchID, qty;

     string ch;
     bool found = false;
     int totalBill;
     showprod();

     cout << "=============================================\n";
     cout << "       Enter Product ID to buy: \n";
     cout << "=============================================\n";

     cout << "Enter Product ID: ";
     cin >> searchID;

     for (int i = 0; i < total; i++)
     {
          if (prod_ID[i] == searchID)
          {
               found = true;
               cout << "Product Found!\n";
               cout << "---------------------------------------------\n";

               cout << "Product ID        : " << prod_ID[i] << endl;
               cout << "Name              : " << prod_Name[i] << endl;
               cout << "Price             : " << prod_price[i] << endl;
               cout << "Quantity Available: " << prod_Qty[i] << endl;

               cout << "Enter Quantity to Buy: ";
               cin >> qty;
               time_t now = time(0);
               tm *ltm = localtime(&now);

               int day = ltm->tm_mday;
               int month = 1 + ltm->tm_mon;
               int year = 1900 + ltm->tm_year;
               if (qty <= prod_Qty[i])
               {
                    prod_Qty[i] = prod_Qty[i] - qty;

                    totalBill = qty * prod_price[i];

                    saveFile();

                    purchase_ID++;

                    cout << "\n=====================================\n";
                    cout << "Purchase Successful!\n";
                    cout << "Total Bill : Rs. " << totalBill << endl;
                    cout << "Remaining Stock : " << prod_Qty[i] << endl;
                    cout << "Bill No : " << purchase_ID << endl;
                    cout << "Date : " << day << "/" << month << "/" << year << endl;
                    cout << "=====================================\n";

                    // Send the completed purchase details to generateBill()
                    generateBill(purchase_ID, prod_ID[i], prod_Name[i], prod_price[i], qty, totalBill, day, month, year);
               }
               else
               {
                    cout << "\nNot Enough Stock Available!\n";
               }
               break;
          }
     }
     if (found == false)
     {
          cout << "Product not found!\n";
     }
     system("pause");
     cout << "Want to buy another product? (y/n): ";
     cin >> ch;
     if (ch == "y" || ch == "Y")
     {
          clrscr();
          buyProd();
     }
     else
     {
          clrscr();
          menu();
     }
}
void Store::updateProd()
{
     int updateID, newPrice, newQty;
     string choice;
     string ch;
     bool found = false;

     cout << "=============================================\n";
     cout << "             UPDATE PRODUCT \n";
     cout << "=============================================\n";

     showprod();

     cout << "---------------------------------------------\n";
     cout << "Enter Product ID to update: ";
     cin >> updateID;

     for (int i = 0; i < total; i++)
     {
          if (prod_ID[i] == updateID)
          {
               found = true;
               cout << "Product Found!\n";
               cout << "---------------------------------------------\n";

               cout << "Product ID        : " << prod_ID[i] << endl;
               cout << "Name              : " << prod_Name[i] << endl;
               cout << "Price             : " << prod_price[i] << endl;
               cout << "Quantity Available: " << prod_Qty[i] << endl;

               cout << "---------------------------------------------\n";
               cout << "\n";
               cout << "What do you want to update?\n";
               cout << "\n1. Price\n2. Quantity\n";
               cout << "Enter your choice: ";
               cin >> choice;
               if (choice == "1")
               {
                    cout << "\nEnter New Price: ";
                    cin >> newPrice;
                    prod_price[i] = newPrice;
               }
               else if (choice == "2")
               {
                    cout << "Enter New Quantity: ";
                    cin >> newQty;
                    prod_Qty[i] = newQty;
               }
               else if (choice == "3")
               {
                    cout << "\nEnter New Price: ";
                    cin >> newPrice;
                    cout << "Enter New Quantity: ";
                    cin >> newQty;

                    prod_price[i] = newPrice;
                    prod_Qty[i] = newQty;
               }
               else
               {
                    cout << "Invalid choice!\n";
                    return;
               }
               saveFile();
               cout << "\nProduct Updated Successfully!\n";
          }
     }
     if (!found)
     {
          cout << "Product not found!\n";
     }
     system("pause");
     cout << "Want to update another product? (y/n): ";
     cin >> ch;
     if (ch == "y" || ch == "Y")
     {
          clrscr();
          updateProd();
     }
     else
     {
          clrscr();
          menu();
     }
}
void Store::displaybill()
{
     fstream file;

     int billNo, id, price, qty, totalBill;
     int searchBill;
     string date, name;
     bool found = false;

     file.open("bill.txt", ios::in);

     if (!file)
     {
          cout << "File Not Found!\n";
          system("pause");
          return;
     }

     cout << "=====================================\n";
     cout << "          DISPLAY BILL\n";
     cout << "=====================================\n";

     cout << "Enter Bill Number : ";
     cin >> searchBill;

     while (file >> billNo >> date >> id >> name >> price >> qty >> totalBill)
     {
          if (billNo == searchBill)
          {
               found = true;

               cout << "\n=====================================\n";
               cout << "     COMPUTER ACCESSORIES STORE\n";
               cout << "=====================================\n";
               cout << "Bill No      : " << billNo << endl;
               cout << "Date         : " << date << endl;
               cout << "Product ID   : " << id << endl;
               cout << "Product Name : " << name << endl;
               cout << "Price        : Rs. " << price << endl;
               cout << "Quantity     : " << qty << endl;
               cout << "-------------------------------------\n";
               cout << "Total Bill   : Rs. " << totalBill << endl;
               cout << "=====================================\n";

               break;
          }
     }

     if (!found)
     {
          cout << "\nBill Not Found!\n";
     }

     file.close();

     system("pause");
     clrscr();
     menu();
}
void Store::generateBill(int billNo, int pID, string pName, int price, int qty, int totalBill, int day, int month, int year)
{
     fstream billFile;

     billFile.open("bill.txt", ios::app);

     if (!billFile)
     {
          cout << "File Opening Error!\n";
          return;
     }

     billFile << billNo << " "
              << day << "/" << month << "/" << year << " "
              << pID << " "
              << pName << " "
              << price << " "
              << qty << " "
              << totalBill << endl;

     billFile.close();

     cout << "\nBill Generated Successfully!\n";
}
void Store::generatereport()
{
     fstream file;

     file.open("bill.txt", ios::in);

     if (!file)
     {
          cout << "Bill file not found!" << endl;
          return;
     }

     string searchDate;
     int billNo, id, price, qty, totalBill;
     string date, name;
     bool found = false;
     int dayTotal = 0;

     cout << "=============================================================\n";
     cout << "               SALES REPORT\n";
     cout << "=============================================================\n";
     cout << "\nEnter Date (DD/MM/YYYY): ";
     cin >> searchDate;

     cout << "\n=============================================================\n";
     cout << "               SALES REPORT\n";
     cout << "Date : " << searchDate << endl;
     cout << "=============================================================\n";
     cout << "Bill\tID\tProduct\t\tPrice\tQty\tTotal\n";
     cout << "-------------------------------------------------------------\n";

     while (file >> billNo >> date >> id >> name >> price >> qty >> totalBill)
     {
          if (date == searchDate)
          {
               found = true;

               cout << billNo << "\t"
                    << id << "\t"
                    << name << "\t\t"
                    << price << "\t"
                    << qty << "\t"
                    << totalBill << endl;

               dayTotal = dayTotal + totalBill;
          }
     }

     if (!found)
     {
          cout << "\nNo Sales Found On " << searchDate << endl;
     }
     else
     {
          cout << "-------------------------------------------------------------\n";
          cout << "Total Sales : Rs. " << dayTotal << endl;
     }

     cout << "=============================================================\n";

     file.close();
}