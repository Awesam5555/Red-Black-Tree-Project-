
#include "RedBlackTree.h"
#include <sstream>
#include <cstring>
#include <iostream>

using namespace std;

//This function used to get the key of a Car which is the combination of vin, model & make
void getCarKey(string oneLine, int& vin, string& model, string& make);

//This function used to get all info. of a Car
void getCarInfo(string oneLine, int& vin, string& model, string& make, double& price);

int main()
{

   int vin;
   string model, make;
   double price;
   string command, oneLine, token;
   string delimiter = ",";

   int pos = 0;

   //Create a RedBlackTree object here, use it throughout the program
   //----
   //----
   RedBlackTree RedBlackT;
   

   do
   {
      getline(cin, oneLine);
      pos = oneLine.find(delimiter);
      token = oneLine.substr(0, pos);
      command = token;
      oneLine.erase(0, pos + delimiter.length());

      if(command.compare("quit")==0)
      {
         cout << "\nCommand: quit" << endl;
         //call the relevant function on the red black tree
         //----
         RedBlackT.~RedBlackTree();
         break;
      }
      else if(command.compare("tree_preorder")==0)
      {
         cout << "\nCommand: tree_preorder" << endl;

         //call the relevant function on the red black tree
         //----
         
         RedBlackT.treePreorder();
      }
      else if(command.compare("tree_inorder")==0)
      {
         cout << "\nCommand: tree_inorder" << endl;

         //call the relevant function on the red black tree
         //----
        
         RedBlackT.treeInorder();
      }
      else if(command.compare("tree_postorder")==0)
      {
         cout << "\nCommand: tree_postorder" << endl;

         //call the relevant function on the red black tree
         //---
         RedBlackT.treePostorder();
      }
      else if(command.compare("tree_minimum")==0)
      {
         cout << "\nCommand: tree_minimum" << endl;

         //call the relevant function on the red black tree
         //----
      RedBlackT.treeMinimum();
      }
      else if(command.compare("tree_maximum")==0)
      {
         cout << "\nCommand: tree_maximum" << endl;

         //call the relevant function on the red black tree
         //----
      RedBlackT.treeMaximum();
      }
      else if(command.compare("tree_predecessor")==0)
      {
         //call the getCarKey function to get the Car key first
         //----
         getCarKey(oneLine, vin, model, make);
         cout << "\nCommand: tree_predecessor" << endl;

         //call the relevant function on the red black tree
         //----
         RedBlackT.treePredecessor(vin,model,make);
      }
      else if(command.compare("tree_successor")==0)
      {
         //call the getCarKey function to get the Car key first
         //----
         getCarKey(oneLine, vin, model, make);
         cout << "\nCommand: tree_successor" << endl;
         //call the relevant function on the red black tree
         //----
         RedBlackT.treeSucessor(vin,model,make);
      }
      else if(command.compare("tree_search")==0)
      {
         //call the getCarKey function to get the Car key first
         //----
         getCarKey(oneLine, vin, model, make);

         cout << "\nCommand: tree_search" << endl;
         //call the relevant function on the red black tree
         //----
         RedBlackT.treeSearch(vin,model,make);
      }
      else if(command.compare("tree_insert")==0)
      {
         //call the getCarInfo function to get the Car key first
         //----
         getCarInfo (oneLine, vin, model, make, price);
         cout << "\nCommand: tree_insert" << endl;
         cout << left;
         cout << setw(8)  << vin
              << setw(12) << model
              << setw(12) << make
              << setw(10) << fixed << setprecision(2) << price << endl;

        //call the relevant function to insert the Car
         //----
         
         RedBlackT.treeInsert(vin,model,make,price);
        }
   } while(true);  //continue until 'quit'
   return 0;
}

//*********************************************************************************
//This function from one line, extracts the vin, model, make of a Car.
//You should already know how to extract tokens from Assignment5.cpp file
void getCarKey(string oneLine, int& vin, string& model, string& make)
{
   //Design your own code here
   //----
   string delimiter = ",";
   int pos=oneLine.find(delimiter);
   string token = oneLine.substr(0,pos);
   pos=oneLine.find(delimiter);
   token = oneLine.substr(0,pos);
   // vin = stoi(token);
   stringstream ss;  
   ss << token;  
   ss >> vin;
   oneLine.erase(0, pos+delimiter.length());

   pos=oneLine.find(delimiter);
   token = oneLine.substr(0,pos);
   model = token;
   oneLine.erase(0, pos+delimiter.length());

   pos=oneLine.find(delimiter);
   token = oneLine.substr(0,pos);
   make = token;
   oneLine.erase(0, pos+delimiter.length());
}

//************************************************************************************************
//This function from one line, extract tokens and get all info. of a Car
void getCarInfo(string oneLine, int& vin, string& model, string& make, double& price)
{
   //Design your own code here
   //----
    string delimiter = ",";
    int pos = oneLine.find(delimiter);
   string token = oneLine.substr(0, pos);
   stringstream vinSS;
   vinSS << token;
   vinSS >> vin;
   oneLine.erase(0, pos + delimiter.length());

    pos=oneLine.find(delimiter);
    token = oneLine.substr(0,pos);
   model = token;
   oneLine.erase(0, pos+delimiter.length());

   pos=oneLine.find(delimiter);
   token = oneLine.substr(0,pos);
   make = token;
   oneLine.erase(0, pos+delimiter.length());

   pos = oneLine.find(delimiter);
   token = oneLine.substr(0, pos);
   stringstream priceSS;
   priceSS << token;
   priceSS >> price;
}