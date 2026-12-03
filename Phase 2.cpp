#include <iostream>
#include <string>
using namespace std;
const int row = 4, col = 5;

int destination(string destinations[],int size) {
	int choice;
	cout << "Choose a destination\n";
	for (int i = 0;i < size;i++) {
		cout << i + 1 << ": " << destinations[i] << endl;
	}
	cin >> choice;
	while (choice > 4 || choice < 1) {
		cout << "ERROR! choose a destination again!\n";
		for (int i = 0;i < size;i++) {
			cout << i + 1 << ": " << destinations[i] << endl;
		}
		cin >> choice;
	}
	return choice;
}
int search(string array[], int size, string entered) {
	int index = -1, i = 0, found = 0;
	while (i < size && found == 0) {
		if (array[i] == entered) {
			found = 1;
			index = i;
		}
		i++;
	}
	return index;
}
void lookup(string destinations[], int size1, string activities[], int size2, int activityR[][col], int rows) {
	string dest, act;
	int destination, activity;
	cout << "This program is case sensitive. type your inputs wisely.\n";
	cout << "Enter name of destination:\n";
	cin >> dest;
	cout << "Enter name of activity:\n";
	cin >> act;
	destination = search(destinations, size1, dest);
	activity = search(activities, size2, act);
	if (destination != -1 && activity != -1) {
		cout << "Cost of activity: " << act << " At destination: " << dest << " PKR per person: " << activityR[destination][activity] << endl;
	}
	else if (destination == -1 && activity >-1) {
		cout << "Destination not found\n";
	}
	else if (activity == -1&& destination>-1) {
		cout << "Activity not found\n";
	}
	else
		cout << "Activity and Destination both not found\n";

}
void menu() {
	cout << "\n------MENU------\n";
	cout << "1. Plan a trip\n"
		<< "2. View available destinations\n"
		<< "3. Look up activity cost\n"
		<< "4. Exit\n";
	
}
//traveller and duration
int travellers() {
	int number;
	cout << "Enter the number of travellers.(1-10)\n";
	cin >> number;
	while (number < 1 || number>10) {
		cout << "ERROR! enter the number of travellers again. (1-10)\n";
		cin >> number;
	}
	return number;
}

int duration() {
	int number;
	cout << "Enter number of days for trip duration(1-30).\n";
	cin >> number;
	while (number > 30 || number < 1) {
		cout << "ERROR! Enter number of days for trip duration again.(1-30).\n";
		cin >> number;

	}
	return number;
}

int  activities(int dest,string activity[], int size,int activityR[][col],int rows) {
	int cost=0, choice;
	int chosen[col] = { 0 };
	dest--;
	cout << "We offer 5 different activities" << endl;
	for (int i = 0;i < size;i++) {
		cout << i + 1 << ": " << activity[i] << " Rs. " << activityR[dest][i] << endl;
	}
	cout << "Note: the cost mentioned is per person\nWould you like to select from these activities? If yes, type the activity's number. If no, type 0\n";
	cin >> choice;
	while (choice < 0 || choice>size) {
		cout << "ERROR!\nWe offer five activities.\n ";
		for (int i = 0;i < size;i++) {
			cout << i + 1 << ": " << activity[i] << " Rs. " << activityR[dest][i] << endl;
		}
		cout << "Note: the cost mentioned is per person\nWould you like to select from these activities? If yes, type the activity's number. If no, type 0\n";
		cin >> choice;
	}
	int count = 0;
	while (choice != 0 && count < size) {
		if (chosen[choice - 1] == 0) {
			cost += activityR[dest][choice - 1];
			chosen[choice - 1] = 1;
			count++;
		}
		else
			cout << "Already added\n";

		cout << "We offer 5 different activities" << endl;
		for (int i = 0;i < size;i++) {
			cout << i + 1 << ": " << activity[i] << " Rs. " << activityR[dest][i] << endl;
		}
		cout << "Note: the cost mentioned is per person\nWould you like to select from these activities? If yes, type the activity's number. If no, type 0\n";
		cin >> choice;
		while (choice < 0 || choice>size) {
			cout << "ERROR!\nWe offer five activities.\n ";
			for (int i = 0;i < size;i++) {
				cout << i + 1 << ": " << activity[i] << " Rs. " << activityR[dest][i] << endl;
			}
			cout << "Note: the cost mentioned is per person\nWould you like to select from these activities? If yes, type the activity's number. If no, type 0\n";
			cin >> choice;
		}
	}
	return cost;
}

int budget() {
	int b;
	cout << "What is your budget for the trip?\n";
	cin >> b;
	while (b < 0) {
		cout << "Error! enter budget again.";
		cin >> b;
	}
	return b;
}
int main() {
	int foodR[row] = { 3000,3000,2000,2500 };
	int accommodationR[row] = { 9000,12000,8000,10000 };
	int transportR[row] = { 4000,15000,6000,8000 };
	int activityR[row][col] = { { 500,1000,800,300,1500 },{ 700,1200,1500,400,2000 }
	,{ 400,900,1000,350,1800 },{ 600,1500,1200,300,2200 } };

	string activity[col] = { "Sightseeing","Hiking","Boating","Museum","Adventure" };

	string destinations[row] = { "Murree","Hunza","Swat","Naran" };

	int total, choice, food, transport, accommodation, dest, tr, dur, bud, act, rooms, nights;
	double perRoom;
	tr = 1;
	bud = -1;
	food = 0;
	transport = 0;
	accommodation = 0;
	act = 0;
	menu();
	cin >> choice;
	while (choice < 1 || choice>4) {
		cout << "ERROR!\n";
		menu();
		cout << "Choose again\n";
		cin >> choice;
	}
	while (choice != 4) {
		switch (choice) {
		case 1: dest = destination(destinations,row);
			if (dest == 1) {
				food = 3000;
				transport = 4000;
			}
			else if (dest == 2) {
				food = 3000;
				transport = 15000;
			}
			else if (dest == 3) {
				food = 2000;
				transport = 6000;
			}
			else if (dest == 4) {
				food = 2500;
				transport = 8000;
			}
			tr = travellers();
			food *= tr;
			transport *= tr;
			rooms = (tr + 1) / 2.0;
			dur = duration();
			food *= dur;
			nights = dur - 1;
			if (dest == 1) {
				accommodation = 9000 * nights * rooms;
			}
			else if (dest == 2) {
				accommodation = 12000 * nights * rooms;
			}
			else if (dest == 3) {
				accommodation = 8000 * nights * rooms;
			}
			else if (dest == 4) {
				accommodation = 10000 * nights * rooms;
			}
			act = activities(dest,activity,col,activityR,row);
			act *= tr;
			total = food + accommodation + transport + act;
			bud = budget();
			if (bud != -1) {
				if (bud >= total)
					cout << "WITHIN BUDGET - remaining PKR" << bud - total << endl;
				else
					cout << "OVER BUDGET - exceeded by PKR " << total - bud << endl;
			}
			cout << "Cost of food: " << food << endl;
			cout << "Cost of transport: " << transport << endl;
			cout << "Cost of accommodation: " << accommodation << endl;
			cout << "Cost of activities: " << act << endl;
			cout << "Total cost of the trip: " << act + accommodation + transport + food;

			break;

		case 2:
			for (int i = 0;i < row;i++) {
				cout << "\n No. " << i + 1 << ": " << destinations[i] << endl;
				cout << " Accommodation(PKR per room per night): " << accommodationR[i] << endl;
				cout << " Transport(PKR per person, return): " << transportR[i] << endl;
				cout << " Food(PKR per person per day): " << foodR[i] << endl;
			}
			break;
		case 3:
			lookup(destinations,row,activity,col,activityR,row);
		}
		menu();
		cin >> choice;
	}
	cout << "Goodbye! Your program has ended.\n";
	return 0;
}
