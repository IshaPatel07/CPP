#include <iostream>
using namespace std;

class Train{
 
    private:
    string trainName;
    string trainTime;
    string source;
    string destination;

public:
   static int trainCount;
   int trainNumber;

   Train(){
    this->trainNumber = 0;
    this->trainName = "";
    this-> source = "";
    this->destination = "";
    this->trainTime = "";
 }
 Train(int trainNumber,
     string trainName, 
     string source,
     string destination,
      string trainTime){
    this->trainNumber = trainNumber;
    this->trainName = trainName;
    this->source = source;
    this->destination = destination;
    this->trainTime = trainTime;
 }

 void inputTrainDetails(){
    cout << "Enter train number: ";
    cin >> trainNumber;
    cout << "Enter train name: ";
    cin >> trainName;
    cout << "Enter source: ";
    cin >> source;
    cout << "Enter destination: ";
    cin >> destination;
    cout << "Enter train time: ";
    cin >> trainTime;
    cout << endl;
 }

 void displayTrainDetails(){
    cout<<"______________________________________________"<<endl;
    cout << "Train Number: " << trainNumber << endl;
    cout << "Train Name: " << trainName << endl;
    cout << "Source: " << source << endl;
    cout << "Destination: " << destination << endl;
    cout << "Train Time: " << trainTime << endl;
    cout<<"______________________________________________"<<endl;
    cout << endl;
 }

static int getTrainCount() {
    return trainCount;
}
};

class RailwaySystem {
private:
    Train train[100];
    int totalTrains;

public:
    RailwaySystem() {
        totalTrains = 0;
    }

    void addTrain() {
        train[totalTrains].inputTrainDetails();
        totalTrains++;
    }

    void displayAllTrains() {
        for (int i = 0; i < totalTrains; i++) {
            train[i].displayTrainDetails();
        }
    }
    void searchTrainByNumber(int number) {
        bool isCheck = false;
        for (int i = 0; i < totalTrains; i++) {
            if (train[i].trainNumber == number) {
                train[i].displayTrainDetails();
                isCheck = true;
                return;
            }
        }
        if (!isCheck) {
            cout << "Train not found." << endl;
        }
    }
};
int main() {
    RailwaySystem System;
    bool isOn = true;

    do{
        int choice;
        cout << endl;
        cout<< " ___________Enter your choice: ___________" << endl;
        cout << "1. Add Train" << endl;
        cout << "2. Display All Trains" << endl;
        cout << "3. Search Train by Number" << endl;
        cout << "4. Exit" << endl;
        cin >> choice;

        switch (choice) {
            case 1:
                System.addTrain();
                break;
            case 2:
                System.displayAllTrains();
                break;
            case 3:
                int trainNumber;
                cout << "Enter train number  ";
                cin >> trainNumber;
                System.searchTrainByNumber(trainNumber);
                break;
            case 4:
                isOn = false;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        } 
    } while (isOn);
    return 0;
}