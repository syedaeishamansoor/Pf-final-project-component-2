// Programming Fundamentals - Component 2 (Phase 1)
// Smart Travel Planner
// Submitted by:
// Hifza Shahid (F26BSCS009)
// Syeda Eisha Mansoor (F26BSCS056)

#include <iostream>
#include <string>
using namespace std;

// Named Constants for Input
const int MIN_MENU = 1;
const int MAX_MENU = 3;
const int MIN_DEST = 1;
const int MAX_DEST = 4;
const int MIN_TRAVELERS = 1;
const int MAX_TRAVELERS = 10;
const int MIN_DAYS = 1;
const int MAX_DAYS = 30;

// Named Constants for Destination Rates (PKR)
const int MURREE_HOTEL = 9000, MURREE_TRANS = 4000, MURREE_FOOD = 3000;
const int HUNZA_HOTEL = 12000, HUNZA_TRANS = 15000, HUNZA_FOOD = 3000;
const int SWAT_HOTEL = 8000, SWAT_TRANS = 6000, SWAT_FOOD = 2000;
const int NARAN_HOTEL = 10000, NARAN_TRANS = 8000, NARAN_FOOD = 2500;

// Named Constants for Activity Prices (PKR)
const int SIGHTSEEING_PRICE = 600;
const int HIKING_PRICE = 1200;
const int BOATING_PRICE = 1100;
const int MUSEUM_PRICE = 350;
const int ADVENTURE_PRICE = 1800;

// Function declarations
int displayMenu();
void viewDestinations();
void destinationRates(int, string&, int&, int&, int&);
void tripInput(string&, int&, int&, int&, int&, int&, int&, string&, int&);
int calculateCost(int, int, int, int, int, int, int&, int&, int&, int&);
bool checkBudget(int, int);
void displayResult(string, int, int, string, int, int, int, int, int, int);
void endProgram();


// Main Menu
int displayMenu()
{
    int choice;

    do
    {
        cout << "\n SMART TRAVEL PLANNER ";
        cout << "\n1. Plan a Trip";
        cout << "\n2. View Destinations";
        cout << "\n3. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice < MIN_MENU || choice > MAX_MENU)
        {
            cout << "Invalid choice! Enter 1, 2 or 3.\n";
        }
    } while (choice < MIN_MENU || choice > MAX_MENU);

    return choice;
}


// View Destinations
void viewDestinations()
{
    cout << "\n AVAILABLE DESTINATIONS ";
    cout << "\n1. Murree - Accommodation: PKR " << MURREE_HOTEL << ", Transport: PKR " << MURREE_TRANS << ", Food: PKR " << MURREE_FOOD;
    cout << "\n2. Hunza  - Accommodation: PKR " << HUNZA_HOTEL << ", Transport: PKR " << HUNZA_TRANS << ", Food: PKR " << HUNZA_FOOD;
    cout << "\n3. Swat   - Accommodation: PKR " << SWAT_HOTEL << ", Transport: PKR " << SWAT_TRANS << ", Food: PKR " << SWAT_FOOD;
    cout << "\n4. Naran  - Accommodation: PKR " << NARAN_HOTEL << ", Transport: PKR " << NARAN_TRANS << ", Food: PKR " << NARAN_FOOD << "\n";
}


// Destination Rates
void destinationRates(int d, string& name, int& hotel, int& transport, int& food)
{
    if (d == 1)
    {
        name = "Murree";
        hotel = MURREE_HOTEL;
        transport = MURREE_TRANS;
        food = MURREE_FOOD;
    }
    else if (d == 2)
    {
        name = "Hunza";
        hotel = HUNZA_HOTEL;
        transport = HUNZA_TRANS;
        food = HUNZA_FOOD;
    }
    else if (d == 3)
    {
        name = "Swat";
        hotel = SWAT_HOTEL;
        transport = SWAT_TRANS;
        food = SWAT_FOOD;
    }
    else
    {
        name = "Naran";
        hotel = NARAN_HOTEL;
        transport = NARAN_TRANS;
        food = NARAN_FOOD;
    }
}


// Trip Input and Validation
void tripInput(string& name, int& people, int& days, int& budget,
    int& hotel, int& transport, int& food, string& activities, int& activityCost)
{
    int d, choice;
    int s = 0, h = 0, b = 0, m = 0, a = 0;

    viewDestinations();

    do
    {
        cout << "\nSelect destination (1-4): ";
        cin >> d;
        if (d < MIN_DEST || d > MAX_DEST)
        {
            cout << "Invalid destination! Please enter 1 to 4.\n";
        }
    } while (d < MIN_DEST || d > MAX_DEST);

    destinationRates(d, name, hotel, transport, food);

    do
    {
        cout << "Enter travelers (1-10): ";
        cin >> people;
        if (people < MIN_TRAVELERS || people > MAX_TRAVELERS)
        {
            cout << "Invalid travelers! Please enter 1 to 10.\n";
        }
    } while (people < MIN_TRAVELERS || people > MAX_TRAVELERS);

    do
    {
        cout << "Enter trip duration (1-30 days): ";
        cin >> days;
        if (days < MIN_DAYS || days > MAX_DAYS)
        {
            cout << "Invalid duration! Please enter 1 to 30 days.\n";
        }
    } while (days < MIN_DAYS || days > MAX_DAYS);

    activities = "";
    activityCost = 0;

    do
    {
        cout << "\n ACTIVITIES ";
        cout << "\n1. Sightseeing - 600";
        cout << "\n2. Hiking - 1200";
        cout << "\n3. Boating - 1100";
        cout << "\n4. Museum - 350";
        cout << "\n5. Adventure - 1800";
        cout << "\n0. Finish";
        cout << "\nChoose activity: ";
        cin >> choice;

        if (choice < 0 || choice > 5)
        {
            cout << "Invalid activity choice! Please enter 1-5 or 0 to finish.\n";
        }
        else if (choice == 1)
        {
            if (s == 1)
                cout << "Activity already added!\n";
            else
            {
                activityCost += SIGHTSEEING_PRICE;
                if (activities != "") activities += ", ";
                activities += "Sightseeing";
                s = 1;
            }
        }
        else if (choice == 2)
        {
            if (h == 1)
                cout << "Activity already added!\n";
            else
            {
                activityCost += HIKING_PRICE;
                if (activities != "") activities += ", ";
                activities += "Hiking";
                h = 1;
            }
        }
        else if (choice == 3)
        {
            if (b == 1)
                cout << "Activity already added!\n";
            else
            {
                activityCost += BOATING_PRICE;
                if (activities != "") activities += ", ";
                activities += "Boating";
                b = 1;
            }
        }
        else if (choice == 4)
        {
            if (m == 1)
                cout << "Activity already added!\n";
            else
            {
                activityCost += MUSEUM_PRICE;
                if (activities != "") activities += ", ";
                activities += "Museum";
                m = 1;
            }
        }
        else if (choice == 5)
        {
            if (a == 1)
                cout << "Activity already added!\n";
            else
            {
                activityCost += ADVENTURE_PRICE;
                if (activities != "") activities += ", ";
                activities += "Adventure";
                a = 1;
            }
        }

    } while (choice != 0);

    do
    {
        cout << "Enter budget (PKR): ";
        cin >> budget;
        if (budget <= 0)
        {
            cout << "Invalid budget! Please enter a value greater than 0.\n";
        }
    } while (budget <= 0);
}


// Budget Check
bool checkBudget(int total, int budget)
{
    if (total <= budget)
        return true;
    else
        return false;
}


// Calculate Trip Cost
int calculateCost(int people, int days, int hotel, int transport, int food, int activityCost,
    int& accommodation, int& transportCost, int& foodCost, int& activitiesCost)
{
    int rooms = (people + 1) / 2;

    accommodation = rooms * (days - 1) * hotel;
    transportCost = people * transport;
    foodCost = people * days * food;
    activitiesCost = people * activityCost;

    return accommodation + transportCost + foodCost + activitiesCost;
}


// Display Trip Result
void displayResult(string name, int people, int days, string activities, int accommodation,
    int transport, int food, int activity, int total, int budget)
{
    cout << "\n TRIP SUMMARY ";
    cout << "\nDestination: " << name;
    cout << "\nTravelers: " << people;
    cout << "\nDuration: " << days << " days";
    cout << "\nActivities: ";

    if (activities == "")
        cout << "None";
    else
        cout << activities;

    cout << "\n\nAccommodation: PKR " << accommodation;
    cout << "\nTransport: PKR " << transport;
    cout << "\nFood: PKR " << food;
    cout << "\nActivities Cost: PKR " << activity;
    cout << "\nTotal Cost: PKR " << total;
    cout << "\nBudget: PKR " << budget;

    if (checkBudget(total, budget))
        cout << "\nWITHIN BUDGET - remaining PKR " << budget - total;
    else
        cout << "\nOVER BUDGET - exceeded by PKR " << total - budget;

}

// Exit Message
void endProgram()
{
    cout << "\nThank you for using Smart Travel Planner!\n";
}


// Main Function 
int main()
{
    int choice;

    do
    {
        choice = displayMenu();

        if (choice == 1)
        {
            string name, activities;
            int people, days, budget;
            int hotel, transport, food, activityCost;
            int accommodation, transportCost;
            int foodCost, activitiesCost, total;

            tripInput(name, people, days, budget, hotel, transport, food, activities, activityCost);

            total = calculateCost(people, days, hotel, transport, food, activityCost,
                accommodation, transportCost, foodCost, activitiesCost);

            displayResult(name, people, days, activities, accommodation, transportCost,
                foodCost, activitiesCost, total, budget);
        }
        else if (choice == 2)
        {
            viewDestinations();
        }
        else if (choice == 3)
        {
            endProgram();
        }

    } while (choice != 3);

    return 0;
}
