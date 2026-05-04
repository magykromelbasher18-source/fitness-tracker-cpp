// bagarb tani.cpp : This file contains the 'main' function. Program execution begins and ends there.
//


#include <iostream>
#include <string>
#include <fstream>
#include <iomanip> 

using namespace std;

struct User {
    string name;
    int age;
    double weight;
    double height;
    double targetweight;
    double targetdistance;
    double targetduration;
};



void loadUserProfile(User& user, const string& filename = "User_info.txt") {
    ifstream inFile;
    inFile.open(filename);

    if (inFile.fail()) {
        cout << "No profile found. Please enter your information." << endl;
        user.name = "";  
        return;
    }

    getline(inFile, user.name);
    inFile >> user.age >> user.weight >> user.height
           >> user.targetweight >> user.targetdistance >> user.targetduration;

    inFile.close();
    cout << "User profile loaded successfully." <<endl;
}

void saveUserProfile(const User& user, const string& filename = "User_info.txt") {
    ofstream outFile;
    outFile.open(filename);

    if (outFile.fail()) {
        cout << "Error: Could not save the profile." <<endl;
        return;
    }

    outFile << user.name << endl
            << user.age << endl
            << user.weight << endl
            << user.height <<endl
            << user.targetweight << endl
            << user.targetdistance << endl
            << user.targetduration << endl;

    outFile.close();
    cout << "User profile saved successfully" <<endl;
}

// Kol el functions beta3et el Activities 

double calculateWalkingCalories(int steps, const User& u, int durationMin) {
    double stepLength = u.height * 0.415;
    double distanceKm = (steps * stepLength) / 1000.0;
    double durationH = durationMin / 60.0;
    double speed = distanceKm / durationH;

    double rate;
    if (speed < 3.0)      
     rate = 0.5;

    else if (speed <= 5.0) 
     rate = 0.75;

    else                  
     rate = 0.9;

    return distanceKm * u.weight * rate;
}

double calculateRunningCalories(double distanceKm, double durationMin, const User& u) {
    double hours = durationMin / 60.0;
    double speed = distanceKm / hours;

    double rate;
    if (speed < 8.0)         
      rate = 0.9;
    else if (speed <= 12.0)  
      rate = 1.03;
    else                     
     rate = 1.2;

    return distanceKm * u.weight * rate;
}

double calculateCyclingCalories(double distanceKm, double durationMin, const User& u) {
    double hours = durationMin / 60.0;
    double speed = distanceKm / hours;

    double rate;
    if (speed < 16.0)         
        rate = 0.5;
    else if (speed <= 25.0)  
        rate = 0.75;
    else                     
        rate = 1.0;

    return distanceKm * u.weight * rate;
}

double calculateWorkoutCalories(const User& u, int durationMin) {
    double rate = 0.1;
    return rate * u.weight * durationMin;
}

double WeightLossKg(double caloriesBurned) {
    return caloriesBurned / 7700.0;
}

double calculateNewWeight(double currentWeight, double caloriesBurned) {
    double weightLoss = WeightLossKg(caloriesBurned);
    return currentWeight - weightLoss;
}



void displayactivities(int type, int steps, const User& u, int durationMin, double distanceKm) {
    double calories = 0.0;

    switch (type) {
    case 1: // Walking
        calories = calculateWalkingCalories(steps, u, durationMin);
        break;
    case 2: // Running
        calories = calculateRunningCalories(distanceKm, durationMin, u);
        break;
    case 3: // Cycling
        calories = calculateCyclingCalories(distanceKm, durationMin, u);
        break;
    case 4: // Workout
        calories = calculateWorkoutCalories(u, durationMin);
        break;
    default:
        cout << "Invalid activity choice." <<endl;
        return;
    }

    cout << "Calories burned: " << calories << " kcal"<<endl;
    double weightLoss = WeightLossKg(calories);
    double newWeight = calculateNewWeight(u.weight, calories);
    cout << "Weight loss: " << weightLoss << " kg "<<endl;
    cout << "Weight after activity: " << newWeight << " kg"<<endl;
}

// lel Update

void updateFitnessGoals(User& user) {
    cout << "\n--- Update Fitness Goals ---"<<endl;
    cout << "Enter new target weight (kg): ";
    cin >> user.targetweight;
    cout << "Enter new target distance (km): ";
    cin >> user.targetdistance;
    cout << "Enter new target duration (min): ";
    cin >> user.targetduration;
}



int main() {
    User user;
    loadUserProfile(user);
    int choice;
    cout << fixed << setprecision(2);

    while (true) {
        cout << "\n--- Fitness Tracker Menu ---"<<endl;
        cout << "1. Add New User"<<endl;
        cout << "2. Enter your Activity"<<endl;
        cout << "3. Update Fitness Goal"<<endl;
        cout << "4. Display User Info"<<endl;
        cout << "5. Save Data"<<endl;
        cout << "6. Load Data"<<endl;
        cout << "7. Exit"<<endl;
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore(); 

        if (choice == 1) { // For Adding new user 
            cout << "Enter your name: ";
            getline(cin, user.name);
            cout << "Enter your age: ";
            cin >> user.age;
            cout << "Enter your weight (kg): ";
            cin >> user.weight;
            cout << "Enter your height (m): ";
            cin >> user.height;
            cout << "Enter your target weight (kg): ";
            cin >> user.targetweight;
            cout << "Enter your target distance (km): ";
            cin >> user.targetdistance;
            cout << "Enter your target duration (min): ";
            cin >> user.targetduration;
            cin.ignore(); 
        }
        else if (choice == 2) { // Users Activity
            int activityType;
            int steps = 0;
            double distanceKm = 0.0;
            int durationMin = 0;

            cout << "endlChoose your activity:"<<endl
                 << "1) Walking"<<endl
                 << "2) Running"<<endl
                 << "3) Cycling"<<endl
                 << "4) Workout"<<endl
                 << "Selection: ";
            cin >> activityType;

            if (activityType == 1)//walking 
            {
                cout << "Enter number of steps: ";
                cin >> steps;
                cout << "Enter duration (minutes): ";
                cin >> durationMin;
            }
            else if (activityType == 2 || activityType == 3) // Running w cycling
            {
                cout << "Enter distance (km): ";
                cin >> distanceKm;
                cout << "Enter duration (minutes): ";
                cin >> durationMin;
            }
            else if (activityType == 4) //workout
            {
                cout << "Enter duration (minutes): ";
                cin >> durationMin;
            }
            else {
                cout << "Invalid activity choice." <<endl;
                continue;
            }

            displayactivities(activityType, steps, user, durationMin, distanceKm);
            // Update user's weight based on activity
            double calories = 0.0;
            switch (activityType) {
            case 1:
                calories = calculateWalkingCalories(steps, user, durationMin);
                break;
            case 2:
                calories = calculateRunningCalories(distanceKm, durationMin, user);
                break;
            case 3:
                calories = calculateCyclingCalories(distanceKm, durationMin, user);
                break;
            case 4:
                calories = calculateWorkoutCalories(user, durationMin);
                break;
            }
            user.weight = calculateNewWeight(user.weight, calories);
        }
        else if (choice == 3) { // Update Fitness Goal
            updateFitnessGoals(user);
        }
        else if (choice == 4) { // Display User Info
            cout << "\n--- User Information ---" <<endl;
            cout << "Name: " << user.name << endl;
            cout << "Age: " << user.age << endl;
            cout << "Weight: " << user.weight << " kg" <<endl;
            cout << "Height: " << user.height << "m" <<endl;
            cout << "Target Weight: " << user.targetweight << " kg" <<endl;
            cout << "Target Distance: " << user.targetdistance << " km" <<endl;
            cout << "Target Duration: " << user.targetduration << " min" <<endl;
        }
        else if (choice == 5) { // Save Data
            saveUserProfile(user);
        }
        else if (choice == 6) { // Load Data
            loadUserProfile(user);
        }
        else if (choice == 7) { // Exit
            cout << "Exiting Fitness Tracker. Goodbye! " <<endl;
            break;
        }
        else {
            cout << "Invalid choice. Please select a number between 1 and 7." <<endl;
        }
    }

    return 0;
}
