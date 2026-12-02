
#include <bits/stdc++.h>
using namespace std;

class Railway
{
private:
    struct Ticket
    {
        int ticketID;
        int trainNo;
        int seatNo;
        char passengerName[50];
        int age;
        int fare;
        int active;
    };

    vector<Ticket> tickets;

    int nextID = 1001;

    string trains[3] =
    {
        "Subarna Express",
        "Ekota Express",
        "Sonar Bangla Express"
    };

    int trainNumbers[3] = {701, 705, 802};

    int fares[3] = {500, 400, 650};

    void loadData()
    {
        ifstream file("tickets.dat", ios::binary);

        if(!file)
            return;

        Ticket t;

        while(file.read((char*)&t, sizeof(Ticket)))
        {
            tickets.push_back(t);

            if(t.ticketID >= nextID)
                nextID = t.ticketID + 1;
        }

        file.close();
    }

    void saveData()
    {
        ofstream file("tickets.dat", ios::binary);

        for(auto t : tickets)
        {
            file.write((char*)&t, sizeof(Ticket));
        }

        file.close();
    }

    int findTrain(int trainNo)
    {
        for(int i = 0; i < 3; i++)
        {
            if(trainNumbers[i] == trainNo)
                return i;
        }

        return -1;
    }

    int findTicket(int id)
    {
        for(int i = 0; i < tickets.size(); i++)
        {
            if(tickets[i].ticketID == id &&
               tickets[i].active == 1)
            {
                return i;
            }
        }

        return -1;
    }

    bool isSeatBooked(int trainNo, int seatNo)
    {
        for(auto t : tickets)
        {
            if(t.trainNo == trainNo &&
               t.seatNo == seatNo &&
               t.active == 1)
            {
                return true;
            }
        }

        return false;
    }

public:

    Railway()
    {
        loadData();
    }

    void displayTrains()
    {
        cout << "\n========== AVAILABLE TRAINS ==========\n";

        cout << left
             << setw(15) << "Train No"
             << setw(25) << "Train Name"
             << setw(10) << "Fare" << endl;

        for(int i = 0; i < 3; i++)
        {
            cout << left
                 << setw(15) << trainNumbers[i]
                 << setw(25) << trains[i]
                 << setw(10) << fares[i] << endl;
        }
    }

    void bookTicket()
    {
        int trainNo, seatNo, age;
        string name;

        displayTrains();

        cout << "\nEnter Train Number: ";
        cin >> trainNo;

        int pos = findTrain(trainNo);

        if(pos == -1)
        {
            cout << "\nInvalid Train Number!\n";
            return;
        }

        cout << "Enter Passenger Name: ";
        cin >> ws;
        getline(cin, name);

        cout << "Enter Passenger Age: ";
        cin >> age;

        if(age <= 0 || age > 120 || name.empty() || name.size() >= 50)
        {
            cout << "\nInvalid passenger information!\n";
            return;
        }

        cout << "Enter Seat Number (1-40): ";
        cin >> seatNo;

        if(seatNo < 1 || seatNo > 40)
        {
            cout << "\nInvalid Seat Number!\n";
            return;
        }

        if(isSeatBooked(trainNo, seatNo))
        {
            cout << "\nSorry! This Seat Is Already Booked.\n";
            return;
        }

        Ticket t;

        t.ticketID = nextID++;
        t.trainNo = trainNo;
        t.seatNo = seatNo;
        strcpy(t.passengerName, name.c_str());
        t.age = age;
        t.fare = fares[pos];
        t.active = 1;

        tickets.push_back(t);

        saveData();

        cout << "\n========== BOOKING SUCCESSFUL ==========\n";

        cout << "Ticket ID      : " << t.ticketID << endl;
        cout << "Passenger Name : " << t.passengerName << endl;
        cout << "Train Name     : " << trains[pos] << endl;
        cout << "Train Number   : " << t.trainNo << endl;
        cout << "Seat Number    : " << t.seatNo << endl;
        cout << "Ticket Fare    : " << t.fare << " BDT\n";
    }

    void searchTicket()
    {
        int id;

        cout << "\nEnter Ticket ID: ";
        cin >> id;

        int pos = findTicket(id);

        if(pos == -1)
        {
            cout << "\nTicket Not Found!\n";
            return;
        }

        int trainPos = findTrain(tickets[pos].trainNo);

        cout << "\n========== TICKET DETAILS ==========\n";

        cout << "Ticket ID      : " << tickets[pos].ticketID << endl;
        cout << "Passenger Name : " << tickets[pos].passengerName << endl;
        cout << "Age            : " << tickets[pos].age << endl;
        cout << "Train Name     : " << trains[trainPos] << endl;
        cout << "Train Number   : " << tickets[pos].trainNo << endl;
        cout << "Seat Number    : " << tickets[pos].seatNo << endl;
        cout << "Ticket Fare    : " << tickets[pos].fare << " BDT\n";
    }

    void cancelTicket()
    {
        int id;

        cout << "\nEnter Ticket ID to Cancel: ";
        cin >> id;

        int pos = findTicket(id);

        if(pos == -1)
        {
            cout << "\nTicket Not Found!\n";
            return;
        }

        tickets[pos].active = 0;

        saveData();

        cout << "\nTicket Cancelled Successfully!\n";
    }

    void displayReservations()
    {
        bool found = false;

        cout << "\n========== ALL RESERVATIONS ==========\n";

        cout << left
             << setw(12) << "Ticket ID"
             << setw(20) << "Passenger"
             << setw(12) << "Train No"
             << setw(10) << "Seat"
             << setw(10) << "Fare" << endl;

        for(auto t : tickets)
        {
            if(t.active == 1)
            {
                found = true;

                cout << left
                     << setw(12) << t.ticketID
                     << setw(20) << t.passengerName
                     << setw(12) << t.trainNo
                     << setw(10) << t.seatNo
                     << setw(10) << t.fare << endl;
            }
        }

        if(!found)
            cout << "\nNo Active Reservations Found!\n";
    }
};

int main()
{
    Railway railway;

    int choice;

    while(true)
    {
        cout << "\n\n====================================\n";
        cout << "       RAILWAY RESERVATION SYSTEM\n";
        cout << "====================================\n";

        cout << "1. Display Available Trains\n";
        cout << "2. Book Ticket\n";
        cout << "3. Search Ticket\n";
        cout << "4. Cancel Ticket\n";
        cout << "5. Display All Reservations\n";
        cout << "6. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                railway.displayTrains();
                break;

            case 2:
                railway.bookTicket();
                break;

            case 3:
                railway.searchTicket();
                break;

            case 4:
                railway.cancelTicket();
                break;

            case 5:
                railway.displayReservations();
                break;

            case 6:
                cout << "\nThank You For Using Railway System!\n";
                return 0;

            default:
                cout << "\nInvalid Choice! Try Again.\n";
        }
    }

    return 0;
}
