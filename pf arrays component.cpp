// Programming Fundamentals - Component 3 (Phase 2)
// Smart Travel Planner
// Submitted by:
// Hifza Shahid (F26BSCS009)
// Syeda Eisha Mansoor (F26BSCS056)

#include <iostream>
#include <string>
using namespace std;

// Global Constants 
const int NUM_DESTINATIONS = 4;
const int NUM_ACTIVITIES = 5;

// Function Declarations
int displayMenu();
int linearSearch(const string arr[], int size, string key);
void viewDestinations(const string destinationNames[], const int accommodationRate[],
    const int transportRate[], const int foodRate[]);
void destinationRates(int d, const string destinationNames[], const int accommodationRate[],
    const int transportRate[], const int foodRate[],
    string& name, int& hotel, int& transport, int& food);
void tripInput(const string destinationNames[], const int accommodationRate[],
    const int transportRate[], const int foodRate[],
    const string activityNames[], const int activityCost[][NUM_ACTIVITIES],
    int& destIndex, string& name, int& people, int& days, int& budget,
    int& hotel, int& transport, int& food, bool selected[]);
int calculateCost(int people, int days, int hotel, int transport, int food,
    int destIndex, const int activityCost[][NUM_ACTIVITIES], const bool selected[],
    int& accommodation, int& transportCost, int& foodCost, int& activitiesCost);
bool checkBudget(int total, int budget);
void displayResult(string name, int people, int days,
    const string activityNames[], const bool selected[],
    int accommodation, int transport, int food, int activity, int total, int budget);
void lookupActivityCost(const string destinationNames[], const string activityNames[],
    const int activityCost[][NUM_ACTIVITIES]);
void endProgram();


// displaying menu for users
int displayMenu()
{
    int choice;

    do
    {
        cout << "\n SMART TRAVEL PLANNER ";
        cout << "\n1. Plan a trip";
        cout << "\n2. View available destinations";
        cout << "\n3. Look up activity cost";
        cout << "\n4. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice < 1 || choice > 4)
        {
            cout << "Invalid choice! Enter 1, 2, 3 or 4.\n";
        }
    } while (choice < 1 || choice > 4);

    return choice;
}


// Linear Search 
int linearSearch(const string arr[], int size, string key)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == key)
        {
            return i;
        }
    }
    return -1;
}


// View Destinations 
void viewDestinations(const string destinationNames[], const int accommodationRate[],
    const int transportRate[], const int foodRate[])
{
    cout << "\n AVAILABLE DESTINATIONS ";
    for (int i = 0; i < NUM_DESTINATIONS; i++)
    {
        cout << "\n" << (i + 1) << ". " << destinationNames[i]
            << " - Accommodation: PKR " << accommodationRate[i]
            << ", Transport: PKR " << transportRate[i]
            << ", Food: PKR " << foodRate[i];
    }
    cout << "\n";
}


// Destination Rates 
void destinationRates(int d, const string destinationNames[], const int accommodationRate[],
    const int transportRate[], const int foodRate[],
    string& name, int& hotel, int& transport, int& food)
{
    int index = d - 1;
    name = destinationNames[index];
    hotel = accommodationRate[index];
    transport = transportRate[index];
    food = foodRate[index];
}


// Trip Input and Validation
void tripInput(const string destinationNames[], const int accommodationRate[],
    const int transportRate[], const int foodRate[],
    const string activityNames[], const int activityCost[][NUM_ACTIVITIES],
    int& destIndex, string& name, int& people, int& days, int& budget,
    int& hotel, int& transport, int& food, bool selected[])
{
    int d, choice;

    viewDestinations(destinationNames, accommodationRate, transportRate, foodRate);

    do
    {
        cout << "\nSelect destination (1-4): ";
        cin >> d;
        if (d < 1 || d > 4)
        {
            cout << "Invalid destination! Please enter 1 to 4.\n";
        }
    } while (d < 1 || d > 4);

    destIndex = d - 1;
    destinationRates(d, destinationNames, accommodationRate, transportRate, foodRate,
        name, hotel, transport, food);

    do
    {
        cout << "Enter travelers (1-10): ";
        cin >> people;
        if (people < 1 || people > 10)
        {
            cout << "Invalid travelers! Please enter 1 to 10.\n";
        }
    } while (people < 1 || people > 10);

    do
    {
        cout << "Enter trip duration (1-30 days): ";
        cin >> days;
        if (days < 1 || days > 30)
        {
            cout << "Invalid duration! Please enter 1 to 30 days.\n";
        }
    } while (days < 1 || days > 30);

    for (int j = 0; j < NUM_ACTIVITIES; j++)
    {
        selected[j] = false;
    }

    do
    {
        cout << "\n ACTIVITIES (" << name << ") ";
        for (int j = 0; j < NUM_ACTIVITIES; j++)
        {
            cout << "\n" << (j + 1) << ". " << activityNames[j]
                << " - " << activityCost[destIndex][j];
        }
        cout << "\n0. Finish";
        cout << "\nChoose activity: ";
        cin >> choice;

        if (choice < 0 || choice > NUM_ACTIVITIES)
        {
            cout << "Invalid activity choice! Please enter 1-5 or 0 to finish.\n";
        }
        else if (choice >= 1 && choice <= NUM_ACTIVITIES)
        {
            int actIndex = choice - 1;
            if (selected[actIndex])
            {
                cout << "Activity already added!\n";
            }
            else
            {
                selected[actIndex] = true;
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


// checking budget
bool checkBudget(int total, int budget)
{
    if (total <= budget)
        return true;
    else
        return false;
}


// Calculating Trip Cost
int calculateCost(int people, int days, int hotel, int transport, int food,
    int destIndex, const int activityCost[][NUM_ACTIVITIES], const bool selected[],
    int& accommodation, int& transportCost, int& foodCost, int& activitiesCost)
{
    int rooms = (people + 1)/ 2;
    int perPersonActivitySum = 0;

    for (int j = 0; j < NUM_ACTIVITIES; j++)
    {
        if (selected[j])
        {
            perPersonActivitySum += activityCost[destIndex][j];
        }
    }

    accommodation = rooms * (days - 1) *hotel;
    transportCost = people *transport;
    foodCost = people * days *food;
    activitiesCost = people * perPersonActivitySum;

    return accommodation + transportCost + foodCost + activitiesCost;
}


// Displaying Result
void displayResult(string name, int people, int days,
    const string activityNames[], const bool selected[],
    int accommodation, int transport, int food, int activity, int total, int budget)
{
    cout << "\n TRIP SUMMARY ";
    cout << "\nDestination: " << name;
    cout << "\nTravellers: " << people;
    cout << "\nDuration: " << days << " days";
    cout << "\nActivities: ";

    bool anySelected = false;
    for (int j = 0; j < NUM_ACTIVITIES; j++)
    {
        if (selected[j])
        {
            if (anySelected)
                cout << ", ";
            cout << activityNames[j];
            anySelected = true;
        }
    }

    if (!anySelected)
        cout << "None";

    cout << "\n\nAccommodation: PKR " << accommodation;
    cout << "\nTransport: PKR " << transport;
    cout << "\nFood: PKR " << food;
    cout << "\nActivities Cost: PKR " << activity;
    cout << "\nTotal Cost: PKR " << total;
    cout << "\nBudget: PKR " << budget;

    if (checkBudget(total, budget))
        cout << "\nWITHIN BUDGET - remaining PKR " << budget - total << "\n";
    else
        cout << "\nOVER BUDGET - exceeded by PKR " << total - budget << "\n";
}


// Look Up Activity Cost 
void lookupActivityCost(const string destinationNames[], const string activityNames[],
    const int activityCost[][NUM_ACTIVITIES])
{
    string destInput, actInput;

    cout << "\nEnter destination name: ";
    cin >> destInput;
    cout << "Enter activity name: ";
    cin >> actInput;

    int destIndex = linearSearch(destinationNames, NUM_DESTINATIONS, destInput);
    int actIndex = linearSearch(activityNames, NUM_ACTIVITIES, actInput);

    if (destIndex != -1 && actIndex != -1)
    {
        cout << "Cost for " << activityNames[actIndex] << " in " << destinationNames[destIndex]
            << ": PKR " << activityCost[destIndex][actIndex] << " per person\n";
    }
    else
    {
        if (destIndex == -1)
            cout << "Destination not found\n";
        if (actIndex == -1)
            cout << "Activity not found\n";
    }
}


// Exit Message
void endProgram()
{
    cout << "\nThank you for using Smart Travel Planner!\n";
}


// Main Function
int main()
{
    // 1D Parallel Arrays for Destinations
    string destinationNames[NUM_DESTINATIONS] = { "Murree", "Hunza", "Swat", "Naran" };
    int accommodationRate[NUM_DESTINATIONS] = { 9000, 12000, 8000, 10000 };
    int transportRate[NUM_DESTINATIONS] = { 4000, 15000, 6000, 8000 };
    int foodRate[NUM_DESTINATIONS] = { 3000, 3000, 2000, 2500 };

    // 1D Array for Activity Names
    string activityNames[NUM_ACTIVITIES] = { "Sightseeing", "Hiking", "Boating", "Museum", "Adventure" };

    // 2D Array for Activity Costs [destination][activity]
    int activityCost[NUM_DESTINATIONS][NUM_ACTIVITIES] =
    {
        { 500, 1000, 800, 300, 1500 },   // Murree
        { 700, 1200, 1500, 400, 2000 },  // Hunza
        { 400, 900, 1000, 350, 1800 },   // Swat
        { 600, 1500, 1200, 300, 2200 }   // Naran
    }


    int choice;
    do
    {
        choice = displayMenu();
        if (choice == 1)
        {
            string name;
            bool selected[NUM_ACTIVITIES];
            int destIndex, people, days, budget;
            int hotel, transport, food;
            int accommodation, transportCost;
            int foodCost, activitiesCost, total;
            tripInput(destinationNames, accommodationRate, transportRate, foodRate,
                activityNames, activityCost,
                destIndex, name, people, days, budget, hotel, transport, food, selected);
            total = calculateCost(people, days, hotel, transport, food,
                destIndex, activityCost, selected,
                accommodation, transportCost, foodCost, activitiesCost);
            displayResult(name, people, days, activityNames, selected,
                accommodation, transportCost, foodCost, activitiesCost, total, budget);
        }
        else if (choice == 2)
        {
            viewDestinations(destinationNames, accommodationRate, transportRate, foodRate);
        }
        else if (choice == 3)
        {
            lookupActivityCost(destinationNames, activityNames, activityCost);
        }
        else if (choice == 4)
        {
            endProgram();
        }
    } while (choice != 4);
    return 0;
}

